#include <stdio.h>
#include <stdlib.h>

/** Constant number that is used to double the size of the inventory each time it needs to be resized */
#define DOUBLE_CAPACITY 2
/** This is the max number of records an Inventory can hold to begin with*/
#define START_CAPACITY 5

/**
    The readLine function reads a single line of input from an input stream and returns it as a string in dynamically allocated memory
    @param fp A pointer to the file that is being read from
    @return character array of the line read from record input
*/
char *readLine(FILE *fp) 
{
    // starting maxCapacity for the strList array
    int maxCapacity = START_CAPACITY;
    int strLength = 0;
    // Dynamically allocate array of characters
    char *strList = (char *)malloc(maxCapacity * sizeof(char));
    int character = fgetc(fp);
    // If first character is EOF
    if(character == EOF) {
        // Free allocated memory
        free(strList);
        return NULL;
    }
    // While not end of the line
    while(character != '\n' && character != EOF) {
        // Resize array if length reaches capacity
        if(strLength >= maxCapacity - 1) {
            maxCapacity *= DOUBLE_CAPACITY;
            // Reallocate memory for strList
            strList = (char *)realloc(strList, maxCapacity * sizeof(char));
        }
        // Sets current index to character read
        strList[strLength] = character;
        // Increments length of string being read
        strLength++;
        character = fgetc(fp);
    }
    // Sets last index to null terminator
    strList[strLength] = '\0';
    return strList;
}