/**
    @file sha25.c
    @author Nikhil Vasudeva (nvasude4)
    This file is responsible for carrying out the individual computations in the 
    SHA256 hash algorithm to produce a SHA256 hash. The hash program will use the update() and digest()
    functions in this file to produce the proper output
 */

#include "sha256.h"
#include <string.h>
#include <stdlib.h>

/** The first sixteen words of an extended message. This will be used in the extendedMessage function */
#define FIRSTSIXTEEN 16
/** Represents a rotation of 7 bits. Used in the extendedMessage function */
#define ROTATESEVEN 7
/** Represents a rotation of 18 bits. Used in the extededMessage function */
#define ROTATEEIGHTTEEN 18
/** Represents a shift of 3 bits to the right */
#define SHIFTTHREE 3
/** Represents a rotation of 17 bits. Used in the extendedMessage function */
#define ROTATESEVENTEEN 17
/** Represents a rotation of 19 bits. Used in the extendedMessage function */
#define ROTATENINETEEN 19
/** Represents a rotation of 13 bits. Used in the Sigma0 function */
#define ROTATENINETEEN 19
/** Represents a rotation of 13 bits. Used in the Sigma0 function */
#define ROTATETHIRTEEN 13
/** Represents a rotation of 22 bits. Used in the Sigma0 function */
#define ROTATETWENTYTWO 22
/** Represents a rotation of 22 bits. Used in the Sigma0 function */
#define ROTATESIX 6
/** Represents a shift of 10 bits to the right*/
#define SHIFTTEN 10
/** Represents a rotation of 11 bits. Used in the Sigma0 function and Sigma1 function */
#define ROTATETELEVEN 11
/** One block of words, which is 16 words*/
#define ONEBLOCK 16
/** Sigma0 calculation */
#define SIGMA0 15
/** Sigma1 Calculation */
#define SIGMA1 2
/** Offset in bits for length field of message */
#define OFFSET 56
/** Number that represents 32 bits in a Word*/
#define WORDBITS 32
/** Represents a rotation of 25 bits. Used in the Sigma1 function*/
#define ROTATE25 25


/**
    This function computes the functionality of the E0() function by the SHA256 algorithm
    @param a The first 32 bit word evaluated in the E0 functionality
    @param b The second 32 bit word evaluated in the E0 functionality
    @param c The third 32 bit word evaluated in the E0 functionality
    @return word computed from the result of the E0 functionality
*/
word Sigma0(word a) {
    return (rotate(a, SIGMA1)) ^ (rotate(a, ROTATETHIRTEEN)) ^ (rotate(a, ROTATETWENTYTWO));
}

/**
    This function computes the functionality of the E1() function by the SHA256 algorithm
    @param a The first 32 bit word evaluated in the E1 functionality
    @param b The second 32 bit word evaluated in the E1 functionality
    @param c The third 32 bit word evaluated in the E1 functionality
    @return word computed from the result of the E1 functionality
*/
word Sigma1(word e) {
    return (rotate(e, ROTATESIX)) ^ (rotate(e, ROTATETELEVEN)) ^ (rotate(e, ROTATE25));
}

/**
    This function computes the functionality of the Ch() function by the SHA256 algorithm
    @param a The first 32 bit word evaluated in the Ch computation
    @param b The second 32 bit word evaluated in the Ch computation
    @param c The third 32 bit word evaluated in the Ma computation
    @return word computed from the result of the Ma computation
*/
word ChFunction(word e, word f, word g) {
    return (e & f) ^ (~e & g);
}

/**
    This function computes the functionality of the Ma() function by the SHA256 algorithm
    @param a The first 32 bit word evaluated in the Ma computation
    @param b The second 32 bit word evaluated in the Ma computation
    @param c The third 32 bit word evaluated in the Ma computation
    @return word computed from the result of the Ma computation
*/
word MaFunction(word a, word b, word c) {
    return (a & b) ^ (a & c) ^ (b & c);
}

/**
    The rotate function is responsible for rotating a val by the given number of bits to the right
    @param val The value being rotated
    @param bits The number of bits its being rotated by
*/
word rotate(word val, int bits) {
    // Temp variables to be used for bit manipulation
    word temp1 = val;
    word temp2 = val;
    // Right shift by number of bits
    temp1 = temp1 >> bits;
    // Left shift by 32-bits 
    temp2 = temp2 << (WORDBITS - bits);
    return temp1 | temp2;
}

/**
    The makeState method is responsible for dynamically allocating memory to the SHAState and
    returning a pointer to it. It also initializes its fields
    @return pointer to the SHAState made.
*/
SHAState *makeState() {
    // Dyamically allocate SHAState
    SHAState *temp = malloc(sizeof(SHAState));
    // Intialize pcount
    temp->pcount = 0;
    // Initialize length
    temp->length = 0;
    // Initialize h array
    for (int i = 0; i < HASH_WORDS; i++) {
        temp->h[i] = initial_h[i];
    }
    // Initialize pending array
    for (int i = 0; i < BLOCK_SIZE; i++) {
        temp->pending[i] = 0;
    }
    // Return pointer to SHAState
    return temp;
}

/**
    This method is responsible for freeing the dynamically allocated SHAState
    @param state A pointer to the SHAState that needs to be freed
*/
void freeState( SHAState *state) {
    free(state);
}

/**
    The extendMessage function is responsible for extending a given 64-byte block
    stored in an array and store it in a 64-word array.
    @param pending A block of 64 bytes
    @param w The extended block that stores a 64-elemeent word array
*/
void extendMessage(byte const pending[BLOCK_SIZE], word w[BLOCK_SIZE]) 
{
    // This loop is for filling the first 16 elements of the extended message. It will contain the same data as the original 64 bytes
    for (int i = 0; i < FIRSTSIXTEEN; i++) {
        int temp = i * 4;
        w[i] = ((word)pending[temp] << BBITS * 3) | ((word)pending[temp + 1] << BBITS * 2) | ((word)pending[temp + 2] << BBITS) | ((word)pending[temp + 3]);
    }
    // Bit manipulation of previous words
    for (int n = ONEBLOCK; n < BLOCK_SIZE; n++) {
        // Rotated 7 bits
        word rotate7Bits  = rotate(w[n - SIGMA0], ROTATESEVEN);
        // Rotated 18 bits
        word rotate18Bits = rotate(w[n - SIGMA0], ROTATEEIGHTTEEN);
        // Shifted right by 3 bits
        word shift3Bits  = w[n - SIGMA0] >> SHIFTTHREE;
        // Combine values
        word combine = rotate7Bits ^ rotate18Bits ^ shift3Bits;

        // Rotate 17 bits
        word rotated17 = rotate(w[n - SIGMA1], ROTATESEVENTEEN);
        // Rotate 19 bits
        word rotated19 = rotate(w[n - SIGMA1], ROTATENINETEEN);
        // Shift right 10 bits
        word shifted10 = w[n - SIGMA1] >> SHIFTTEN;
        // Combine values
        word combine2 = rotated17 ^ rotated19 ^ shifted10;

        // Combine the total values
        w[n] = w[n - FIRSTSIXTEEN] + combine + w[n - ROTATESEVEN] + combine2;
    }
}

/**
    The compression is the SHA256 compression function and is responsible for processing 64 byte blocks in the pending state array
    and then updating the hash state depending on the message. It is used by both update() and digest() function.
    @param state A pointer to the SHAState that is being updated in the compression
*/
void compression(SHAState *state) 
{
    // Stores temporary sums during compression rounds
    word sum1;
    word sum2;
    // Store the extended message
    word w[BLOCK_SIZE];
    // Temporary variables for holding hash values during compression rounds
    word hash1;
    word hash2;
    word hash3;
    word hash4;
    word hash5;
    word hash6;
    word hash7;
    word hash8;
    // Fill up the w array to store extended message
    extendMessage(state->pending, w);
    int index = 0;
    // Initialize hash values to current hash
    hash1 = state->h[index];
    index++;
    hash2 = state->h[index];
    index++;
    hash3 = state->h[index];
    index++;
    hash4 = state->h[index];
    index++;
    hash5 = state->h[index];
    index++;
    hash6 = state->h[index];
    index++;
    hash7 = state->h[index];
    index++;
    hash8 = state->h[index];

    unsigned int i = 0;
    // Iterates through extended message
    while (i < BLOCK_SIZE) {
        // Calculates temporary sum
        sum1 = Sigma0(hash1) + MaFunction(hash1, hash2, hash3);
        // Calculates temporary sum
        sum2 = w[i] + constant_k[i] + Sigma1(hash5) + ChFunction(hash5, hash6, hash7) + hash8;
        // Rotates the hash values for next iteration round in the compression
        hash8 = hash7;
        hash7 = hash6;
        hash6 = hash5;
        hash5 = hash4 + sum2;
        hash4 = hash3;
        hash3 = hash2;
        hash2 = hash1;
        hash1 = sum1 + sum2;
        i++;
    }

    // Sum up the compressed versions to the current hash value for each state
    // Sum index 8 to compressed hash
    state->h[index] += hash8;
    index--;
    // Sum index 6 to compressed hash
    state->h[index] += hash7;
    index--;
    // Sum index 5 to compressed hash
    state->h[index] += hash6;
    index--;
    // Sum index 4 to compressed hash
    state->h[index] += hash5;
    index--;
    // Sum index 3 to compressed hash
    state->h[index] += hash4;
    index--;
    // Sum index 2 to compressed hash
    state->h[index] += hash3;
    index--;
    // Sum index 1 to compressed hash
    state->h[index] += hash2;
    index--;
    // Sum index 0 to compressed hash
    state->h[index] += hash1;
}   

/**
    The update function is responsible for taking input data and puts them into 64-byte blocks 
    and compresses them. It is called when new input is needed for processing. 
    @param state A pointer to the state that is being updated by the function
    @param data The input data that is to be processed. Comes in an array of bytes
    @param len The number of bytes in the input data byte array.
*/
void update(SHAState *state, const byte data[], int len) {
    // Index to see how much of the array has been updated
    int index = 0;
    // If there is enough data to process current block
    if (len + state->pcount >= BLOCK_SIZE && state->pcount > 0) {
        // Number of bytes left to complete block
        int numBytesLeft = BLOCK_SIZE - state->pcount;
        // Fill block with bytes from data
        for (int i = 0; i < numBytesLeft; i++) {
            state->pending[state->pcount + i] = data[index + i];
        }
        // Call compression method
        compression(state);
        // Update total length by a full block
        state->length += BLOCK_SIZE;
        // Reset count because block is done being processed
        state->pcount = 0;
        // Change index to go past updated data
        index += numBytesLeft;
    }
    // Process blocks from input data
    for (;index + BLOCK_SIZE <= len; index += BLOCK_SIZE) {
        // Copy a block from the input data to pending array
        for (int j = 0; j < BLOCK_SIZE; j++) {
            state->pending[j] = data[index + j];
        }
        compression(state);
        // Update length to the amount processed
        state->length += BLOCK_SIZE;
    }
    // If there is remaining bytes
    if (len > index) {
        // Copy remaining bytes to the pending array
        for (int n = 0; n < len - index; n++) {
            state->pending[state->pcount + n] = data[index + n];
        }
        // Update pcount with number of bytes added
        state->pcount += len - index;
    }
}

/**
    The digest method is responsible for adding padding to input and copying the procesed hash values to an array
    @param state A pointer to the SHAState of the SHA256 algorithm
    @param hash The array that is used to store the final has values computed from the digest functionality
*/
void digest(SHAState *state, word hash[HASH_WORDS])
{
    // Variable to hold total bits
    unsigned long long numBits = (state->pcount + state->length) * BBITS;
    state->pending[state->pcount] = 1<<7;
    // Update pcount
    state->pcount++;
    // Pad the block until 56 byte are filled
    for (; state->pcount < BLOCK_SIZE - BBITS; state->pcount++) {
        state->pending[state->pcount] = 0;
    }
    // Check if there is enough space left for 64-bits
    if (state->pcount > BLOCK_SIZE - BBITS) {
        // For loop to add padding to block. Fills empty space with 0
        for (; state->pcount < BLOCK_SIZE; state->pcount++) {
            state->pending[state->pcount] = 0;
        }
        // Compress full block
        compression(state);
        state->pcount = 0;
    }
    // Pad the block until 56 bytes are filled
    for (; state->pcount < BLOCK_SIZE - BBITS; state->pcount++) {
        state->pending[state->pcount] = 0;
    }

    for (int i = 0; i < BBITS; i++) {
        state->pending[BLOCK_SIZE - BBITS + i] = (numBits >> (OFFSET - i * BBITS));
    }
    compression(state);
    // Copy hash value into hash array
    for (int i = 0; i < HASH_WORDS; i++) {
        hash[i] = state->h[i];
    }
}