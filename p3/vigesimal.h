/**
    @file vigesimal.h
    @author Nikhil Vasudeva (nvasude4)
    This is the header file for vigesimal.c
*/

#include <stdio.h>
#include <stdbool.h>
#include "check.h"

/** Base of the number system we're implementing. */
#define BASE 20

/** Maximum number of characters needed to print the largest number. */
#define MAX_NUMBER_LEN 16

/**
    Skips white space until it hits a character in the file. 
    @param input A pointer to the file that input characters are being read from
    @return ascii value of the character read in after skipping white space     
*/
int skipWhitespace(FILE *input);
/**
    This method is responsible for reading an operand in base 20 and 
    converting it to a number in base 10, and stores the base 10 value
    in the *val pointer.
    @param val The A pointer to a converted base10 value
    @param input The input file where the base20 number is being read fron
    @return true or false to dictate whether the input was valid and properly read
*/
bool parseNumber(long *val, FILE *input);
/**
    Converts the number of the parameter val from base10 to base20
    and prints it to a file
    @param val The base10 value that is being converted to base20
    @param output The output file that the base20 value is being printed out to
*/
void printNumber(long val, FILE *output);
/**
   Helper method to convert negative and positive digits to its corresponding Base20 value
   @param digit The digit that is being converted, whether negative or positive
   @return BASE20 version of digit
*/
char digitToCharacter(int digit);