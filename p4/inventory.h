/**
    @file inventory.h
    @author Nikhil Vasudeva (nvasude4)
    This file represents the header for for the inventory.c class
*/

#include <stdbool.h>


/** The maximum number of characters a Genre field in a record file can hold (including null terminator ) */
#define GENRE_SIZE 13
/** The maximum number of characters the Artist field in a record file can hold (including null terminator) */
#define ARTIST_SIZE 31
/** The number of strings/numbers that should be in the first line of each record while reading records from a file */
#define FIRST_LINE 3

/** This struct represents a Record. A record contains a unique id, a genre of music, number of copies, an artist, and a title */
typedef struct {
    int id;
    char genre[GENRE_SIZE];
    int copies;
    char artist[ARTIST_SIZE];
    char title[ARTIST_SIZE];
} Record;

/** This struct represents an Inventory. An inventory contains an array of pointers to Records, a count to dictate size of array, and a max capacity of the array*/
typedef struct {
    Record **list;
    int count;
    int capacity;
} Inventory;

/**
    The makeInventory method creates an Inventory Struct by dynamically allocating memory and initializes the inventory's fields
    @return A pointer to the Inventory being created
*/
Inventory *makeInventory();

/**
    The freeInventory function is a helper responsible for freeing the memory that was dynamically allocated to the Inventory
    @param inventory A pointer to the inventory being freed
*/
void freeInventory(Inventory *inventory);

/**
    The readRecords method is responsible for reading all records from a record file and filling up the resizable array
    in the Inventory with pointers to the records being read.
    @param filename A pointer to the record file name
    @param inventory A pointer to the inventory being filled
*/
void readRecords(char const *filename, Inventory *inventory);

/**
    The sortRecords method sorts the list of record pointers using qsort in the inventory given a function pointer for sorting
    @param inventory A pointer to the inventory that needs to be sorted
    @param compare A pointer to the function that will be used to sort the inventory
*/
void sortRecords(Inventory *inventory, int (* compare) (void const *va, void const *vb));

/**
    The listRecords method is responsible for printing records given a pointer to a test function to determine
    what records should be printed
    @param inventory A pointer to the inventory that will be listed with its records
    @param test A function pointer that will be used to determine what records should be printed from the inventory
    @param str The string that will be used to decide what function to use to determine what records to print (Eg. "genre")
*/
void listRecords( Inventory *inventory, bool (*test)( Record const *record, char const *str ), char const *str);

/**
    Helper function that is used to compare records by id for sorting in the sortRecords method (compare paramter)
    @param aptr The first record that is being used for comparison
    @param bptr The second record that is being used for comparison
    @return -1,0,1 to denote what record id is greater

*/
int compareID(void const *aptr, void const *bptr);

/**
    Helper function that always returns true. Is used as the test parameter in the listRecords method. Used for the "list" functionality
    @param record A pointer to the record that is being tested for (not actually used because just returns true)
    @param str A pointer to the string that will be tested (not actually used because just returns true)
    @return true
*/
bool trueFunc(Record const *record, char const *str);

/**
    Helper function that returns true if genre matches str. Function that is used in the listRecords method. Used for the 
    "list genre" functionality
    @param record A pointer to the record that is being tested for
    @param str The string that the record's genre is being compared to for the test function parameter in listRecords
    @return true or false depending on whether genre input string is equal to record's genre
*/
bool checkGenre(Record const *record, char const *str);

/**
    Helper function that is used to compare records by artist, title, and id in that order for sorting in the sortRecords method (compare paramter)
    @param aptr The first record that is being used for comparison
    @param bptr The second record that is being used for comparison
    @return -1,0,1 to denote what record is greater
*/
int compareGenre(void const *aptr, void const *bptr);
