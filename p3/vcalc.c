/**
    @file vcalc.c
    @author Nikhil Vasudeva (nvasude4)
    This class is responsible for to parse and evaluate mathematical expressions,
    and output the results to a file in base20. It contains the main() function
    and is the foundation for the Base 20 calculator class design 
 */

#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

#include "vigesimal.h"
#include "check.h"

/** Requried input-file argument. */
#define INPUT_ARG 1

/** Optional, output-file argument. */
#define OUTPUT_ARG 2

/** Represents the possible variables names (a-z) which will be stored with a value in the store array */
#define ALPHABET 26

/** Global long array that represents the values of variables read from input (a-z)*/
long store[ALPHABET] = {0};

/**
    This method is responsible for telling the user of the program how to use the 
    command line application
*/
static void usage()
{
    fprintf( stderr, "usage: vcalc INPUT-FILE [OUTPUT-FILE]\n" );
    exit( EXIT_FAILURE );
}

/**
    Helper method that checks whether a character is an operator. It's purpose
    is to simply clean up code for neatness. It is used in the parseExpression()
    method
    @param character The character being checked for an operator
    @return boolean value that shows whether the character parameter is an operator
*/
bool operatorChecker(int character) 
{
    if (character != '/' && character != '*' && character != '-' && character != '+') {
        return true;
    }
    return false;
}
/**
   Helper method that skips the rest of the statement if an invalid character 
   or expression takes place. The purpose of this method is to help clean up 
   the parseStatement method from calling the body of this method everytime it
   returns false.
   @param input The input file that characters are being read from
*/
void skipper(FILE *input) 
{
    char tempInvalid = fgetc(input);
    while(tempInvalid != EOF && tempInvalid != ';') {
        tempInvalid = fgetc(input);
    }
}

/**
    This method is responsible for reading and parsing the next operand from the input stream
    and store its value into the *val pointer. If the operand is a variable, it stores
    its value in the *vname pointer. 
    @param val The pointer to the value of the parsed base20 operand
    @param vname The pointer to the name of a variable
    @return boolean value dictating whether the operand that was parsed is valid
*/
bool parseOperand(long *val, char *vname, FILE *input) 
{
    // Character after white space
    int character = skipWhitespace(input);
    // If character equals EOF
    if(character == -1) {
        return false;
    }
    // If character is a variable
    if(character >= 'a' && character <= 'z') {
        // Stores character in *vname pointer
        *vname = (char) character;
        // Stores value into the global array
        *val = store[character - 'a'];
        return true;
    }
    // If the character read is negative and a base20 number
    else if(character == '-' || (character <= 'T' && character >= 'A')) {
        // Sets vname pointer to null terminator
        *vname = '\0';
        ungetc(character, input);
        // Parses the base20 number using parseNumber
        return parseNumber(val, input);
    }
    return false;
}

/**
    Reads an expression of operands and operators and computes the result in base20. Stores
    the computed value in the *result pointer. Returns whether if the expression was parsed
    successfully and valid
    @param result The pointer to the value of the result from the parsed expression
    @param left The value of the first operand
    @param input The input file where the expression is being read from
*/
bool parseExpression(long *result, long left, FILE *input) 
{
    // Value of the current operand being parsed
    long temp = 0;
    // Name of the variable that has a value 
    char name;
    // Temporary variable that stores the left most value in the expression being parses
    long leftTemp = left;
    // Represents the operator symbol
    char symbol = ' ';
    *result = leftTemp;
    while (true) {
        // If operator has been read
        if (symbol != ' ') {
            if (!parseOperand(&temp, &name, input)) {
                return false;
            }
            // If operator is a +
            if(symbol == '+') {
                if(!add(result, *result, temp)) {
                    return false;
                }
            }
            // If operator is a -
            else if(symbol == '-') {
                if(!subtract(result, *result, temp)) {
                    return false;
                }
            }
            // If operator is a /
            else if (symbol == '/') {
                if(!divide(result, *result, temp)) {
                    return false;
                }
            }
            // If operator is a *
            else if (symbol == '*') {
                if(!multiply(result, *result, temp)) {
                    return false;
                }
            }
            // If not a valid operator
            else {
                return false;
            }
        } 
        // Stores the value of the variable in the store global array
        if(name != '\0') {
                temp = store[name - 'a'];
        }
        int character = skipWhitespace(input);
        // If the character is at the end of the expression
        if (character == ';') {
            break;
        }
        // If the character is an operator
        if (operatorChecker(character)) {
            ungetc(character, input);
            if(symbol == ' '){
                if (!parseOperand(&temp, &name, input)) {
                    return false;
                }
                *result = temp;
                continue;
            }
        }
        symbol = (char) character;
    }
    return true;
}
/**
    This function is responsible for reading in a statement from an input file
    and prints out the value of expressions to an output stream. It returns a boolean value
    dictating whether the input contained a valid statement
    @param stmtNum The statement number that is being parsed
    @param input The input file where statements are being read from
    @param output The output file where statements are being read from
*/
bool parseStatement(int stmtNum, FILE *input, FILE *output) 
{
    // The name of the variable in a statement
    char name = '\0';
    // Dictates whether variable has been read
    int checker = 0;
    // Temporary variable to get value of an operand or variable
    long temp;
    // If parseOperand is not valid
    if (!parseOperand(&temp, &name, input)) {
        if (!feof(input)) {
            fprintf(output, "S%d: invalid", stmtNum);
            fprintf(output, "\n");
        }
        skipper(input);
        return false;
    }
    // If variable has been found
    if (name != '\0') {
        checker = 1;
    }
    int character = skipWhitespace(input);
    // If an equal sign character has not been read
    if (character != '=') {
        long answer;
        ungetc(character, input);
        // If parseExpression is invalid
        if (!parseExpression(&answer, temp, input)) {
            fprintf(output, "S%d: invalid", stmtNum);
            fprintf(output, "\n");
            skipper(input);
            return false;
        }
        fprintf(output, "S%d: ", stmtNum);
        // Prints out value of expression
        printNumber(answer, output);
        fprintf(output, "\n");
    } else {
        // If variable has been found
        if (checker == 1) {
            // If parseExpression is invalid
            if (!parseExpression(&temp, 0, input)) {
                fprintf(output, "S%d: invalid", stmtNum);
                fprintf(output, "\n");
                skipper(input);
                return false;
            }
            // Stores value of variable into temp
            store[name - 'a'] = temp;
        } else {
            fprintf(output, "S%d: invalid", stmtNum);
            fprintf(output, "\n");
            skipper(input);
            return false;
        }
    }
    return true;
}
/**
    The main function is responsible for carrying out the functionality of the program. It takes an input file
    and output file and parses statements from the input file and outputs the value of these statements to the output file.
    It checks for improper or unopenable files, and invalid statements from the input file.
    @param numArguments The number of input arguments in the command line
    @param array An array of character pointers that point to the arguments that are being used in the program
*/
int main(int numArguments, char *array[]) 
{
    // Checks for valid number of arguments
    if (numArguments < INPUT_ARG) {
        // Calls usage function 
        usage();
    }
    // Opens input file
    FILE *inputFile = fopen(array[INPUT_ARG], "r");
    // Error case for input file when not able to be opened
    if (!inputFile) {
        fprintf(stderr, "Can't open file: %s\n", array[1]);
        return EXIT_FAILURE;
    }
    // Sets output default to the standard output
    FILE *outputFile = stdout;
    if (numArguments == OUTPUT_ARG + 1) {
        outputFile = fopen(array[OUTPUT_ARG], "w");
        // Error case for output file if it cannot be opened
        if (!outputFile) {
            fprintf(stderr, "Can't open file: %s\n", array[1]);
            fclose(inputFile);
            return EXIT_FAILURE;
        }
    }
    int statementNum = 1;
    // Parse statements until it reaches end of file or fails 
    while (true) {
        if (!parseStatement(statementNum++, inputFile, outputFile)) {

        }
        // Checks if end of file has been reachde
        if (feof(inputFile)) {
            break;
        }
    }
    // Close input and output file
    fclose(inputFile);
    fclose(outputFile);
    return EXIT_SUCCESS;
}


