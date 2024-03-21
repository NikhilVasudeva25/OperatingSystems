/**
    @file vinyl.c
    @author Nikhil Vasudeva (nvasude4)
    The vinyl.c file represents a system where a user can order music vinyl records from an Inventory
    of records and check them out. The vinly program is the main functionality class between the inventory
    and input files. 
*/
#include "inventory.h"
#include "input.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

/** The maximum number of characters a command can take, including null terminator (Longest command is checkout) */
#define COMMAND 9

/** The number of letters the word "genre" and "order" has plus the null terminator. Used for the genre input in "list genre (genre)" */
#define GENRE_NUM_LETTERS 6 

/** An OrderItem is a struct that contains a pointer to a record and a number of copies associated to that record */
typedef struct {
    Record *record;
    int copies;
} OrderItem;

/** An Order struct represents a user's order of vinyl records. It consists of a list of OrderItems, the number of OrderItems, and a max capacity */
typedef struct {
    OrderItem **list;
    int count;
    int capacity;
} Order;

/**
    The makeOrder is a helper method that creates a user Order Struct by dynamically allocating memory 
    and initializing its fields. The function has the same functionality as the makeInventory method.
    @return A pointer to the Order created
*/
static Order *makeOrder() 
{
    // Dynamically allocate memory for Order
    Order* order = (Order*)malloc(sizeof(Order));
    int startCapacity = START_CAPACITY;
    // Dynamically allocate memory for OrderItem pointers in the Order field list
    order->list = (OrderItem**)malloc(sizeof(OrderItem*) * startCapacity);
    order->count = 0;
    // Set capacity to 5
    order->capacity = startCapacity;
    return order;
}

/**
    The freeOrder function is a helper method responsible for freeing the memory that was dynamically allocated to the Order Struct
    @param order A pointer to the order being freed
*/
static void freeOrder(Order *order) 
{
    // Iterate through the order list field
    for(int i = 0; i < order->count; i++) {
        // If an OrderItem exists
        if(order->list[i] != NULL) {
            free(order->list[i]);
        }
    }
    // Free list of OrderItem pointers
    free(order->list);
    // Free Order
    free(order);
}

/**
    The addToOrder method is a helper method that is responsible for adding an record Order
    based off id and # of copies to an Order struct by searching through an Inventory of records
    @param order A pointer to the Order struct
    @param inventory A pointer to the Inventory struct
    @param id The id of the record being added to the order
    @param copies The number of copies that the user wants to add to the Order
*/
static void addToOrder(Order *order, Inventory *inventory, int id, int copies) 
{
    Record* tempRecord = NULL;
    // Search through inventory for the requested record
    for(int i = 0; i < inventory->count; i++) {
        // If record exists in inventory
        if(inventory->list[i]->id == id) {
            tempRecord = inventory->list[i];
        }
    }
    // Error Check (If record does not exist in inventory)
    if(tempRecord == NULL) {
        printf("Invalid command");
        printf("\n");
        return;
    }
    // Error check (If user requests too many copies)
    if(copies > tempRecord->copies) {
        printf("Invalid command\n");
        return;
    }
    // Iterate through current order
    for(int i = 0; i < order->count; i++) {
        // If the record already exists in the order
        if(order->list[i]->record->id == id) {
            // Update number of copies for record in order
            order->list[i]->copies += copies;
            return;
        }
    }
    // Resize Order if needed
    if(order->count >= order->capacity) {
        int tempCapacity = order->capacity * DOUBLE_CAPACITY;
        order->list = realloc(order->list, tempCapacity * sizeof(OrderItem *));
        order->capacity = tempCapacity;
    }
    // If OrderItem does not exist in current Order
    OrderItem *temp = (OrderItem *)malloc(sizeof(OrderItem));
    // Set number of copies requested to temp
    temp->copies = copies;
    // Set record to record for OrderItem
    temp->record = tempRecord;
    // Set the Order's list index to the temp orderItem
    order->list[order->count] = temp;
    // Update count for the OrderItem in Order
    order->count += 1;
}

/**
    The removeOrderItem function is a helper method for removing an OrderItem from the current user Order
    @param order A pointer to the current order
    @param id The id of the orderItem record being removed from the current Order
    @param copies The number of copies of the OrderItem record that the user wants to remove from the Order
*/
static void removeOrderItem(Order *order, int id, int copies) 
{
    // Checker to see if id of OrderItem record exists in current Order
    int checker = 0;
    // Iterate through order
    for(int i = 0; i < order->count; i++) {
        // If OrderItem record exists in current Order
        if(order->list[i]->record->id == id) {
            checker = 1;
            // If copies parameter is not greater than current # of copies for OrderItem
            if((order->list[i]->copies - copies) > 0) {
                // Update number of copies in OrderItem
                order->list[i]->copies -= copies;
                return;
            }
            // If copies is == to num of copies wanting to be removed
            else if((order->list[i]->copies - copies) == 0) {
                free(order->list[i]);
                // Shift all elements because OrderItem must be removed
                for(int n = i; n < order->count - 1; n++) {
                    order->list[n] = order->list[n+1];
                }
                // Update count
                order->count -= 1;
                order->list[order->count] = NULL;
            }
        }
    }
    // If OrderItem was never found in Order
    if(checker == 0) {
        printf("Invalid command\n");
    }
}

/**
    The checkout function is a helper function that is responsible for checking out the Order of the user
    and clearing the entire current Order. This function is responsible for the "checkout" functionality 
    from input
    @param order A pointer to the Order that will be checked out
    @param inventory A pointer to the current inventory
*/
static void checkout(Order *order, Inventory *inventory) 
{
    for(int i = 0; i < order->count; i++) {
        for(int n = 0; n < inventory->count; n++) {
            // If id in inventory iteration is equal to iteration of the id in the Order
            if(order->list[i]->record->id == inventory->list[n]->id) {
                // After checkout, the number of copies in the inventory should be updated to how many the user took out
                inventory->list[n]->copies -= order->list[i]->copies;
            }
        }
        // Free pointer to the OrderItem
        free(order->list[i]);
    }
    // Free Order list of pointers
    free(order->list);
    // Update count
    order->count = 0;
    // Update capacity
    order->capacity = 0;
    order->list = NULL;
}

/**
    The main method is responsible for the functionality of the entire vinyl program. It reads file input and adjusts
    the Order of a User accordingly. Furthermore, the main method fills an Inventory of vinly records by reading text
    from record files. If the user checks their current order out, the Inventory and its fields are updated based off 
    what the user Ordered.
    @param arguments The number of arguments the standard input has
    @param argumentArray An array that contains the standard input in each index individually
    @return program exist status
*/
int main(int arguments, char *argumentArray[])
{
    // If number of input arguments is less than 2 (error case)
    if(arguments < 2) {
        fprintf(stderr, "usage: vinyl record-file+\n");
        exit(1);
    }
    // Allocate memory for inventory
    Inventory *inventory = makeInventory();
    // Allocate memory for current user Order
    Order *order = makeOrder();
    // Record files that are being read
    FILE *file;
    for(int i = 1; i < arguments; i++) {
        // Open record file
        file = fopen(argumentArray[i], "r");
        // Error check for null file
        if(file == NULL) {
            fprintf(stderr, "Can't open file: %s\n", argumentArray[i]);
            exit(1);
        }
        // Call read records to fill up Inventory with record
        readRecords(argumentArray[i], inventory);
        // Close file
        fclose(file);
    }
    char command[COMMAND];
    int numMatches;
    char dummy[GENRE_NUM_LETTERS];
    char genre[GENRE_SIZE];
    // Keep iterating until error or end of file
    while(true) {
        printf("cmd> ");
        // If end of file is reached
        if((numMatches = scanf("%s", command)) == EOF) {
            // Free order
            free(order);
            // Free the inventory
            freeInventory(inventory);
            return EXIT_SUCCESS;
        }
        // If command is present
        if(numMatches == 1) {
            // If command is quit
            if(strcmp(command, "quit") == 0) {
                printf("quit\n");
                // Free Order
                freeOrder(order);
                // Free Inventory
                freeInventory(inventory);
                return EXIT_SUCCESS;
            }
            // If command is checkout
            if(strcmp(command, "checkout") == 0) {
                printf("checkout\n");
                // Checkout the user Order
                checkout(order, inventory);
                printf("\n");
            }
            // If command is add
            if(strcmp(command, "add") == 0) {
                int id;
                int copies;
                // If input id and copies exists
                if(scanf("%d%d", &id, &copies) == 2) {
                    printf("add %d %d\n", id, copies);
                    // add the requested OrderItem to the Order
                    addToOrder(order, inventory, id, copies);
                    printf("\n");
                }
                // If input id and copies does not exist
                else {
                    printf("add %d\n", id);
                    printf("Invalid command\n");
                    printf("\n");
                }
            }
            // If command is remove
            if(strcmp(command, "remove") == 0) {
                int id;
                int copies;
                // If input id and copies exists
                if(scanf("%d%d", &id, &copies) == 2) {
                    printf("remove %d %d\n", id, copies);
                    // Remove requested orderItem from Order
                    removeOrderItem(order, id, copies);
                    printf("\n");
                }
            }
            // If command is list
            if(strcmp(command, "list") == 0) {
                char next = getchar();
                // If the command is just to list the Inventory
                if(next == '\n' || next == EOF) {
                    printf("list\n");
                    // Sort the Inventory records by Id
                    sortRecords(inventory, compareID);
                    printf("ID  Artist                         Title                          Genre        Copies\n");
                    // List the inventory records
                    listRecords(inventory, trueFunc, NULL);
                }
                // If command is not just "list"
                else if(next == ' ') {
                    scanf("%20s", dummy);
                    // If user wants to list the type of genre from Inventory
                    if(strcmp(dummy, "genre") == 0 && scanf("%13s", genre) == 1) {
                        printf("list genre %s\n", genre);
                        // Sort the records in the inventory by the artist, title, then id
                        sortRecords(inventory, compareGenre);
                        printf("ID  Artist                         Title                          Genre        Copies\n");
                        // List out the records by Genre
                        listRecords(inventory, checkGenre, genre);
                    }
                    // If the user wants to list the order
                    else if(strcmp(dummy, "order") == 0) {
                        printf("list order\n");
                        printf("ID  Artist                         Title                          Genre        Copies\n");
                        // Iterates through Order to list it
                        for(int i = 0; i < order->count; i++) {
                            printf("%3d %-30s %-30s %-12s %6d\n", order->list[i]->record->id, order->list[i]->record->artist, order->list[i]->record->title,
                            order->list[i]->record->genre, order->list[i]->copies);
                        }
                        printf("\n");
                    }
                    // Invalid command 
                    else {
                        scanf("%13s", genre);
                        printf("list %s %s\n", dummy, genre);
                        printf("Invalid command\n");
                        printf("\n");
                    }
                }
            }
        }
    }
    // Free the dynamically allocated memory in the inventory
    freeInventory(inventory);
    // Free the dynamically allocated memory in the order
    freeOrder(order);
    // Exit status
    return EXIT_SUCCESS;
}