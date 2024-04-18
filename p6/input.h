/**
    @file input.h
    @author Nikhil Vasudeva (nvasude4)
    This file is the header file for input.c
*/

/**
    The readLine function reads a single line of input from stdin and returns it as a string in dynamically allocated memory.
    @return character array of the line read from stdin, or NULL if end-of-file is reached before any characters are read.
*/
char *readLine();