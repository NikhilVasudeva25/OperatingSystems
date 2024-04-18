/**
    @file driver.c
    @author Nikhil Vasudeva
    The driver runs the main functionality of the Generic Trie Map by taking in user commands
    from standard input to alter or retrieve key/value pairs in a Map.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "map.h"
#include "value.h"
#include "input.h"
#include <ctype.h>

/** Max number of characters in a command. Largest command length is "remove" which contains 6 letters + terminator */
#define COMMANDSIZE 7

/** Self created maximum size for number of characters in a key */
#define BUFFERSIZEKEY 1000

/** Self created maximum size for number of characters in a value */
#define BUFFERSIZEVALUE 100

/** Represents number of characters in word "set" + null terminator. Used in sscanf in main method */
#define NUMCHARACTERSSET 4

/** Constant to see if two parameters were read properly from sscanf. Used in main method */
#define PARAMETERNUMBERCHECKER 2

/** Represents number of characters in word "remove" + null terminator. Used in sscanf in main method */
#define NUMCHARACTERSREMOVE 7

/**
    This is a helper method that checks if a key string contains anything outside of the allowed range of ! -> ~
    @param temp String that is being checked for
    @return bool value dictating whether string key is allowed or not
*/
static bool stringChecker(char temp[BUFFERSIZEKEY]) 
{
    // Iterate through string
    for(int i = 0; i < strlen(temp); i++) {
        // Check if valid
        if(temp[i] < '!' || temp[i] > '~') {
            return false;
        }
    }
    return true;
}

/**
    The main method carries out the main functionality of the generic trie map program by reading user input and proccessing it
    by using methods from map.c, value.c, and input.c
    @return program exit status
*/
int main() 
{
    // Dynamically allocate the Map
    Map *m = makeMap();
    // Pointer to the string that contains the input from readLine
    char *input;
    // String value to hold command
    char command[COMMANDSIZE];
    // Hold key
    char key[BUFFERSIZEKEY];
    // Hold value
    char value[BUFFERSIZEVALUE];
    // Checks for invalid extra input
    char dummyChecker[1];
    printf("cmd> "); 
    // While lines are being read from stdin
    while ((input = readLine()) != NULL) {
        // If command was scanned
        if (sscanf(input, "%s", command) == 1) {
            // If command is quit
            if(strcmp(command, "quit") == 0) {
                printf("quit\n");
                free(input);
                break;
            }
            // If command is size
            if(strcmp(command, "size") == 0) {
                printf("size\n");
                printf("%d\n", mapSize(m));
                printf("\n");
            }
            // If command is set
            if(strcmp(command, "set") == 0) {
                // If there is a key and value
                if(sscanf(input + NUMCHARACTERSSET, "%1000s %99s", key, value) == PARAMETERNUMBERCHECKER) {
                    // Checks for valid string
                    if(stringChecker(key)) {
                        Value *temp = NULL;
                        // If value is digit or double
                        if(isdigit(value[0]) || value[0] == '-') {
                            if((temp = parseInteger(value)) == NULL) {
                                temp = parseDouble(value);
                            }
                        } else if(value[0] == '\"') {
                            // If value is string
                            temp = parseString(value);
                        }
                        // Call set to map
                        if(temp) {
                            mapSet(m, key, temp);
                            printf("%s\n", input);
                            printf("\n");
                        }
                    }
                    // Invalid input
                    else {
                        printf("%s\n", input);
                        printf("invalid\n");
                        printf("\n");

                    }
                }
            }
            // If command is get
            if(strcmp(command, "get") == 0) {
                printf("get ");
                // If there is a key after get
                if(sscanf(input + NUMCHARACTERSSET, "%1000s %1s", key, dummyChecker) == 1) {
                    Value *temp = mapGet(m, key);
                    // If key exists
                    if(temp != NULL) {
                        printf("%s\n", key);
                        // Call toString for value
                        char *tempVal = temp->toString(temp);
                        printf("%s\n", tempVal);
                        free(tempVal);  
                    }
                    // Invalid input
                    else {
                        printf("%s\n", key);
                        printf("invalid");
                        printf("\n");
                    }
                }
                // If there is still input after "get [key]". This is also invalid
                else {
                    printf("%s\n", input +  NUMCHARACTERSSET);
                    printf("invalid");
                    printf("\n");
                }
                printf("\n");
            }
            // If command is plus
            if(strcmp(command, "plus") == 0) {
                printf("plus ");
                // Check for key and value after plus input
                if(sscanf(input + NUMCHARACTERSSET + 1, "%100s %99s", key, value) == PARAMETERNUMBERCHECKER) {
                    // Current value of the key
                    Value *current = mapGet(m, key);
                    // Temp value that will be added to current
                    Value *temp = NULL;
                    // If value is digit or float
                    if(isdigit(value[0]) || value[0] == '-') {
                        // If value is double
                        if((temp = parseInteger(value)) == NULL) {
                            temp = parseDouble(value);
                            if(temp != NULL) {
                                // Add current and temp together
                                current->plus(current, temp);
                                printf("%s ", key);
                                // Call toString of value
                                char *tempVal = temp->toString(temp);
                                printf("%s\n", tempVal);
                                printf("\n");
                                // Free tempVal value pointer
                                free(tempVal);
                                // free temp pointer
                                temp->destroy(temp);
                            }
                        }
                        else {
                            // This block of code is used if value is integer
                            current->plus(current, temp);
                            printf("%s ", key);
                            // Call toString
                            char *tempVal = temp->toString(temp);
                            printf("%s\n", tempVal);
                            printf("\n");
                            // Free tempVal pointer
                            free(tempVal);
                            // Free temp pointer
                            temp->destroy(temp);
                        }
                    // If value is string
                    } else if(value[0] == '\"') {
                        temp = parseString(value);
                        // Concatenate strings together
                        current->plus(current, temp);
                        printf("%s ", key);
                        // call toString of temp and store in pointer
                        char *tempVal = temp->toString(temp);
                        printf("%s\n", tempVal);
                        printf("\n");
                        // Free tempVal pointer
                        free(tempVal);
                        // Free temp pointer
                        temp->destroy(temp);
                    }
                }
            }
            // If command is remove
            if(strcmp(command, "remove") == 0) {
                printf("remove ");
                if(sscanf(input + NUMCHARACTERSREMOVE, "%s", key)) {
                    // remove key-value pair from map
                    mapRemove(m, key);
                    printf("%s\n", key);
                    printf("\n");
                }

            }
        }
        // Free input pointer
        free(input);
        printf("cmd> "); 
    }
    // Free the map
    freeMap(m);
    return 0;
}
