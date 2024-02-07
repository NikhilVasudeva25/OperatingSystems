/**
    @file input.h
    @author Nikhil Vasudeva (nvasude4)
    This file represents the header file for input.c 
 */

#include "replace.h"
#include <stdbool.h>

/**
    Reads in a word or multiple words in one input line 
    and fills up the word array with each character read in
    @param word The array that will be filled up with the characters read 
*/
void readWord(char word[FIELD_MAX + 1]);

/**
    Reads in a full line of of a madlib as input and fills 
    line array with the input text
    @param line The array that is being filled with the input text being read
    @return boolean value dictating if text was read or not
*/
bool readLine(char line[LINE_MAX + 1]);