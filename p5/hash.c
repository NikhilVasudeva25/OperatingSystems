/**
    @file hash.c
    @author Nikhil Vasudeva (nvasude4)
    The hash program computes a unique cryptographic hash depending on file or standard input.
    Such computation is very commonly used for authentication, security, and signature purposes.
*/
#include "sha256.h"
#include <stdio.h>
#include <stdlib.h>

/** A buffer size for the array for reading data */
#define BUFFER 2056

/**
    The main method is responsible for carrying out the main foundation of the SHA256 algorithm computation for hashing.
    It opens up a file input or standard input and calls the SHA256.c methods to compute a hash using the SHA256 algorithm.
    @param numArguments The number of arguments in the argument array
    @param argumentArray A pointer to the array that holds the arguments
    @return program exit status
*/
int main(int numArguments, char *argumentArray[]) {
    // Create state pointer
    SHAState *state = makeState();
    // Default file to standard input
    FILE *file = stdin;
    if (numArguments == 2) {
        file = fopen(argumentArray[1], "rb");
        if (file == NULL) {
            fprintf(stderr, "%s: No such file or directory\n", argumentArray[1]);
            freeState(state);
            return EXIT_FAILURE;
        }
    // If too many parameters
    } else if (numArguments > 2) {
        // Error message
        fprintf(stderr, "usage: hash [input_file]\n");
        // Frees dynamically allocated state
        freeState(state);
        return EXIT_FAILURE;
    }
    // Array to store bytes read from file
    byte buffer[BUFFER];
    int numBytes = 0;
    // Current character being read from file
    int character;
    while ((character = fgetc(file)) != EOF) {
        buffer[numBytes] = character;
        numBytes++;
        // If number of bytes is equal to buffer
        if (numBytes == sizeof(buffer)) {
            update(state, buffer, numBytes);
            numBytes = 0;
        }
    }
    if (numBytes > 0) {
        update(state, buffer, numBytes);
    }
    // If file is not standard, then close it
    if (file != stdin) {
        fclose(file); 
    }
    // Create hash array to put hash values in through digest
    word hash[HASH_WORDS];
    // Call digest on hash array
    digest(state, hash);
    // Output hash in hex
    for (int i = 0; i < HASH_WORDS; i++) {
        printf("%08x", hash[i]);
    }
    // Print new line
    printf("\n");
    // Free the dynamically allocated state
    freeState(state);
    return EXIT_SUCCESS;
}