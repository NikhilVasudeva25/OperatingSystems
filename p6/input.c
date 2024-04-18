/**
    @file input.c
    @author Nikhil Vasudeva (nvasude4)
    This class is responsible for reading a line of input from standard input. It contains one method
    called readLine that returns a pointer to the line of input read
*/
#include <stdio.h>
#include <stdlib.h>

/** Constant number that is used to double the size of the buffer each time it needs to be resized */
#define DOUBLE_CAPACITY 2
/** This is the max number of characters an initial buffer can hold */
#define START_CAPACITY 5

/**
    The readLine function reads a single line of input from stdin and returns it as a string in dynamically allocated memory.
    @return character array of the line read from stdin, or NULL if end-of-file is reached before any characters are read.
*/
char *readLine() 
{
    // Starting maximum capacity for the strList array.
    int maxCapacity = START_CAPACITY;
    int strLength = 0;
    // Dynamically allocate an array of characters.
    char *strList = (char *)malloc(maxCapacity * sizeof(char));
    int character = fgetc(stdin); // Read from standard input
    // If first character is EOF, free allocated memory and return NULL.
    if (character == EOF) {
        free(strList);
        return NULL;
    }
    // While not end of the line and not EOF
    while (character != '\n' && character != EOF) {
        // Resize array if length reaches capacity
        if (strLength >= maxCapacity - 1) {
            maxCapacity *= DOUBLE_CAPACITY;
            // Reallocate memory for strList
            char *temp = (char *)realloc(strList, maxCapacity * sizeof(char));
            strList = temp;
        }
        // Set current index to character read and increment length
        strList[strLength++] = character;
        character = fgetc(stdin); // Continue reading from standard input
    }
    // Set last index to null terminator
    strList[strLength] = '\0';
    return strList;
}