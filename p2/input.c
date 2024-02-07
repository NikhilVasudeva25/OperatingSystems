/**
    @file input.c
    @author Nikhil Vasudeva (nvasude4)
    This class is responsible for the functionality of the 
    madlib class. It contains two methods that are responsible for
    reading in the five words that will be used for replacement and 
    reading in the madlib lines that will be replaced with the five
    original words
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "input.h"

/**
    Reads in a word or multiple words in one input line 
    and fills up the word array with each character read in
    @param word The array that will be filled up with the characters read 
*/
void readWord(char word[FIELD_MAX + 1])
{
    // Current idx that is being filled in the word array
    int idx = 0;
    // The current character that is being read from the getchar() method
    char c;
    
    while ((c = getchar()) != -1 && c != '\n') {
        // Checks if the input being read is greater than the character limit
        if (idx >= FIELD_MAX) {
            exit(102);
        }
        // Checks if the input being read are valid characters
        if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '-' || c == ' ' || c == '\'')) {
            exit(102);
        }
        word[idx] = c; 
        idx = idx + 1;
    }
    //Sets null terminator at the end of the array
    word[idx] = '\0'; 
}

/**
    Reads in a full line of of a madlib as input and fills 
    line array with the input text
    @param line The array that is being filled with the input text being read
    @return boolean value dictating if text was read or not
*/
bool readLine( char line [LINE_MAX + 1] ) 
{
    // Current index that is being filled in the line array
    int idx = 0;
    // Represents the current character being read
    char character = ' ';
    while ((character = getchar()) != -1) {
        // Checks if end of line has been reached 
        if (idx >= LINE_MAX || character == '\n') {
            // Sets index to null terminator
            line[idx] = '\0'; 
            return true;
        }
        line[idx] = character;
        idx = idx + 1;
    }
    return false;
}