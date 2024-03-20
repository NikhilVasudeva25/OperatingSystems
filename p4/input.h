/**
    @file input.h
    @author Nikhil Vasudeva (nvasude4)
    The input.h file represents the header file for input.c
*/

#include <stdio.h>
#include <stdlib.h>

/** Constant number that is used to double the size of the inventory each time it needs to be resized */
#define DOUBLE_CAPACITY 2

/** This is the max number of records an Inventory can hold to begin with*/
#define START_CAPACITY 5

/**
    The readLine function reads a single line of input from an input stream and returns it as a string in dynamically allocated memory
    @param fp A pointer to the file that is being read from
*/
char *readLine(FILE *fp);