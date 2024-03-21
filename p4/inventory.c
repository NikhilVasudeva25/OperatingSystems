/**
    @file inventory.c
    @author Nikhil Vasudeva (nvasude4)
    The inventory.c file is responsible for managing an Inventory Struct of vinyl records.
    This includes filling records to the inventory with its respective characteristics (genre, artist, etc.)
    and listing out each record in the inventory.
*/

#include "input.h"
#include "inventory.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

/** The maximum number of characters a Genre field in a record file can hold (including null terminator ) */
#define GENRE_SIZE 13
/** The maximum number of characters the Artist field in a record file can hold (including null terminator) */
#define ARTIST_SIZE 31
/** The number of strings/numbers that should be in the first line of each record while reading records from a file */
#define FIRST_LINE 3


/**
    The resize method is a helper method that doubles the holding capacity of the inventory whenever it fills up.
    This helper method is used in the readRecords method
    @param inventory A pointer to the inventory being used
*/
static void resize(Inventory *inventory)
{
    // If the number of records in the inventory is equal to the max capacity
    if(inventory->count >= inventory->capacity) {
        // Double capacity
        int tempCapacity = inventory->capacity * DOUBLE_CAPACITY;
        // Reallocate memory of the list field in the inventory
        inventory->list = realloc(inventory->list, tempCapacity * sizeof(Record*));
        // Set capcaity to new capacity
        inventory->capacity = tempCapacity;
    }
}

/**
    The makeInventory method creates an Inventory Struct by dynamically allocating memory and initializes the inventory's fields
    @return A pointer to the Inventory being created
*/
Inventory *makeInventory()
{
    // Dynamically allocates memory for inventory
    Inventory *inv = (Inventory *)malloc(sizeof(Inventory));
    int startCapacity = START_CAPACITY;
    // Dynamically allocates a list of size 5 to the list field
    inv->list = (Record **)malloc(startCapacity * sizeof(Record*));
    inv->count = 0;
    inv->capacity = startCapacity;
    // Return pointer to inventory
    return inv;
}

/**
    The freeInventory function is a helper method responsible for freeing the memory that was dynamically allocated to the Inventory
    @param inventory A pointer to the inventory being freed
*/
void freeInventory(Inventory *inventory) 
{
    for(int i = 0; i < inventory->count; i++) {
        if(inventory->list[i] != NULL) {
            // Frees individual records in the list of Records
            free(inventory->list[i]);
        }
    }
    // Frees the resizable array of pointers in the Inventory
    free(inventory->list);
    // Frees the Inventory struct
    free(inventory);
}

/**
    The readRecords method is responsible for reading all records from a record file and filling up the resizable array
    in the Inventory with pointers to the records being read.
    @param filename A pointer to the record file name
    @param inventory A pointer to the inventory being filled
*/
void readRecords(char const *filename, Inventory *inventory)
{
    // Opening up the record file for reading
    FILE *file = fopen(filename, "r");
    // Keeps reading until end of file or error in reading the file
    while(true) {
        // ID of the record being read
        int id;
        // # of copies for the record being read
        int copies;
        // The genre of the record being read
        char genre[GENRE_SIZE];
        // The entire first line of information for each record
        char *firstLine = readLine(file);
        // If end of file has been reached
        if(firstLine == NULL) {
            break;
        }
        // If there is not three pieces of information on the first line of the file
        if(sscanf(firstLine, "%d%12s%d", &id, genre, &copies) != FIRST_LINE) {
            fprintf(stderr, "Invalid record file: %s\n", filename);
            exit(1);
        }
        if(id < 0) {
            fprintf(stderr, "Invalid record file: %s\n", filename);
            exit(1);
        }
        // If the number of copies is negative
        if(copies < 0) {
            fprintf(stderr, "Invalid record file: %s\n", filename);
            exit(1);
        }
        if(strlen(genre) > GENRE_SIZE - 1) {
            fprintf(stderr, "Invalid record file: %s\n", filename);
            exit(1);
        }
        // Free memory for first line pointer
        free(firstLine);
        // Reads second line of a record from record file 
        char *artist = readLine(file);
        // If second line is empty
        if(artist == NULL) {
            fprintf(stderr, "Invalid record file: %s\n", filename);
            exit(1);
        }
        // If number of characters in second line of record is too large
        if(strlen(artist) > ARTIST_SIZE) {
            fprintf(stderr, "Invalid record file: %s\n", filename);
            exit(1);
        }
        // Reads third line (title) of record from record file
        char *title = readLine(file);
        // If there is no third line
        if(title == NULL) {
            fprintf(stderr, "Invalid record file: %s\n", filename);
            exit(1);
        }
        if(strlen(title) > ARTIST_SIZE - 1) {
            fprintf(stderr, "Invalid record file: %s\n", filename);
            exit(1);
        }
        Record *exists = NULL;
        // Loops through inventory list of records to check if Record being read already exists in Inventory
        for(int i = 0; i < inventory->count; i++) {
            // If this record already exists in the inventory
            if(inventory->list[i]->id == id) {
                // If the record already in the inventory is the same as the one being read
                if(strcmp(inventory->list[i]->artist, artist) == 0 && strcmp(inventory->list[i]->title, title) == 0 
                    && strcmp(inventory->list[i]->genre, genre) == 0) {
                    exists = inventory->list[i];
                }
                // If the artist and title of the record being read is not the same as the record already in the inventory even though it has the same id
                else {
                    fprintf(stderr, "Invalid record file: %s\n", filename);
                    exit(1);
                }
            }
        }
        // If the record being read does already exist in the Inventory
        if(exists == NULL) {
            // Check if inventory needs to be resized
            resize(inventory);
            // Allocate memory for new record
            Record *temp = (Record *)malloc(sizeof(Record));
            // Next Couple of lines just initializes its field and sets last index to null terminator if needed
            temp->id = id;
            temp->copies = copies;
            strcpy(temp->genre, genre);
            temp->genre[strlen(temp->genre)] = '\0';
            strcpy(temp->artist, artist);
            temp->artist[strlen(temp->artist)] = '\0';
            strcpy(temp->title, title);
            temp->title[strlen(temp->title)] = '\0';
            inventory->list[inventory->count++] = temp;
        }
        // If record does exist in the inventory, update the number of copies
        else {
            exists->copies += copies;
        }
        // Free memory for artist
        free(artist);
        // Free memory for title
        free(title);
    }
    // Close the file being read to avoid leak
    fclose(file);
}

/**
    The sortRecords method sorts the list of record pointers using qsort in the inventory given a function pointer for sorting
    @param inventory A pointer to the inventory that needs to be sorted
    @param compare A pointer to the function that will be used to sort the inventory
*/
void sortRecords(Inventory *inventory, int (*compare) (void const *va, void const *vb))
{
    // Calls qsort to sort the records in the inventory
    qsort(inventory->list, inventory->count, sizeof(inventory->list[0]), compare);
}

/**
    The listRecords method is responsible for printing records given a pointer to a test function to determine
    what records should be printed
    @param inventory A pointer to the inventory that will be listed with its records
    @param test A function pointer that will be used to determine what records should be printed from the inventory
    @param str The string that will be used to decide what function to use to determine what records to print (Eg. "genre")
*/
void listRecords(Inventory *inventory, bool (*test) (Record const *record, char const *str), char const *str)
{
    // Lists through the inventory list
    for(int i = 0; i < inventory->count; i++) {
        // If the test function pointer returns true
        if(test(inventory->list[i], str)) {
            // Prints the record
            printf("%3d %-30s %-30s %-12s %6d\n", inventory->list[i]->id, inventory->list[i]->artist, 
            inventory->list[i]->title, inventory->list[i]->genre, inventory->list[i]->copies);
        }
    }
    printf("\n");
}

/**
    Helper function that always returns true. Is used as the test parameter in the listRecords method. Used for the "list" functionality
    @param record A pointer to the record that is being tested for (not actually used because just returns true)
    @param str A pointer to the string that will be tested (not actually used because just returns true)
    @return true
*/
bool trueFunc(Record const *record, char const *str) 
{
    return true;
}

/**
    Helper function that returns true if genre matches str. Function that is used in the listRecords method. Used for the 
    "list genre" functionality
    @param record A pointer to the record that is being tested for
    @param str The string that the record's genre is being compared to for the test function parameter in listRecords
    @return true or false depending on whether genre input string is equal to record's genre
*/
bool checkGenre(Record const *record, char const *str) 
{
    // If the records genre is the same as the string input one
    if(strcmp(record->genre, str) == 0) {
        return true;
    }
    else {
        return false;
    }
}

/**
    Helper function that is used to compare records by id for sorting in the sortRecords method (compare paramter)
    @param aptr The first record that is being used for comparison
    @param bptr The second record that is being used for comparison
    @return -1,0,1 to denote what record id is greater

*/
int compareID(void const *aptr, void const *bptr)
{
    // Pointer to aptr (I saw this is how your supposed to do it in the lecture slides??)
    Record const *a = *(Record const **)aptr;
    // Pointer to bptr
    Record const *b = *(Record const **)bptr;
    // If id is < 
    if(a->id < b->id) {
        return -1;
    }
    // If id is equal
    else if(a->id == b->id) {
        return 0;
    }
    // If id is greater
    else {
        return 1;
    }
}

/**
    Helper function that is used to compare records by artist, title, and id in that order for sorting in the sortRecords method (compare paramter)
    @param aptr The first record that is being used for comparison
    @param bptr The second record that is being used for comparison
    @return -1,0,1 to denote what record is greater
*/
int compareGenre(void const *aptr, void const *bptr)
{
    // Pointer to aptr
    Record const *a = *(Record const **)aptr;
    // Pointer to bptr
    Record const *b = *(Record const **)bptr;
    // If artist for a is greater
    if(strcmp(a->artist, b->artist) > 0) {
        return 1;
    }
    // If artist for a is less than b
    else if(strcmp(a->artist, b->artist) < 0) {
        return -1;
    }
    // Compare by title now
    else {
        // If a is greater
        if(strcmp(a->title, b->title) > 0) {
            return 1;
        }
        // If a is lesser
        else if(strcmp(a->title, b->title) < 0) {
            return -1;
        }
        // Compare by id now
        else {
            // If id for a is greater
            if(a->id > b->id) {
                return 1;
            }
            // If id for a is lesser
            else if(a->id < b->id) {
                return -1;
            }
            // If id is equal
            else {
                return 0;
            }
        }
    }
}

