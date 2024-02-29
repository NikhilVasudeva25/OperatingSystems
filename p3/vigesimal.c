/**
    @file vigesimal.c
    @author Nikhil Vasudeva (nvasude4)
    This class is responsible for reading in numeric values from an input file
    and output its corresponding base20 value in an output file
 */
#include "vigesimal.h"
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
int skipWhitespace(FILE *input) 
{
    // A temporary variable to the character being read
    int character = fgetc(input);
    // Loops until character is not a space or new line
    while(character != EOF && (character == ' ' || character == '\n')) {
        character = fgetc(input);
    }
    return character;
}

/**
    This method is responsible for reading an operand in base 20 and 
    converting it to a number in base 10, and stores the base 10 value
    in the *val pointer.
    @param val The A pointer to a converted base10 value
    @param input The input file where the base20 number is being read fron
    @return true or false to dictate whether the input was valid and properly read
*/
bool parseNumber(long *val, FILE *input) 
{
     // Temporary pointer value
    *val = 0;
     // boolean variable to check if val is negative
    bool negative = false;
    // Represents the current character being read
    int character = fgetc(input); 
    // Checks invalid input of double --. Eg. --BAT. Also checks if number is negative
    if (character == '-') {
        // If there is negative symbol before the number being read, then set negative value to true
        negative = true;
        character = fgetc(input);
        if(character == '-') {
            return false;
        }
    }
    // While loop that reads in a base20 number
    while (character >= 'A' && character <= 'T') {
        // Converts from Base20 to base10 using ascii codes
        int num = character - 'A';
        // Slides digits a place value to the left
        if (!multiply(val, *val, BASE)) {
            return false;
        }
        // Adds digit to update val
        if (!add(val, *val, num)) {
            //printf("hello");
            return false;
        }
        character = fgetc(input);
    }
    // Makes val negative if the negative is true
    if (negative) {
        *val *= -1;
    }
    // Puts back last character read
    ungetc(character, input);
    return true;
}
/**
    Converts the number of the parameter val from base10 to base20
    and prints it to a file
    @param val The base10 value that is being converted to base20
    @param output The output file that the base20 value is being printed out to
*/
void printNumber(long val, FILE *output) {
    // Case checker to handle negative values
    if(val < 0) {
        fputc('-', output);
        val = val * -1;
    }
    // Case checker to handle when val equals 0
    if(val == 0) {
        fputc('A', output);
    }
    // Index to store characters in the following digits array
    int idx = 0;
    // Array that stores each value. Bounded by maximum number of characters needed to print the largest number
    char digits[MAX_NUMBER_LEN + 1];
    // While there are still digits left to print
    while(val != 0) {
        // Get the next digit from the val number
        int d = val % BASE;
        //printf("%d - ", d);
        // Converts from base10 digit to base20 using helper method
        char character = digitToCharacter(d);
        // Store digit in the string array
        digits[idx] = character;
        // increment index
        idx++;
        // Moves remaining digits to the right
        val = val / BASE;    
    }
    // Puts a null terminator at the end of the array
    digits[idx] = '\0';
    // Prints out the digits in reverse order to output file
    for(int n = idx - 1; n >= 0; n--) {
        fputc(digits[n], output);
    }
}
/**
   Helper method to convert negative and positive digits to its corresponding Base20 value
   @param digit The digit that is being converted, whether negative or positive
   @return BASE20 version of digit
*/
char digitToCharacter(int digit) {
    // If digit is negative
    if(digit < 0) {
        // Make digit positive and convert to following Base20 value
        digit = digit * -1;
        return 'A' + digit;
    }
    return 'A' + digit;
}