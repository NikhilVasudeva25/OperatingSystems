/**
    @file sha256.h
    @author Nikhil Vasudeva (nvasude4)
    This is the header file for the sha256.c file. It defines constants and method headers
    that is used in the sha256 file.
*/

#ifndef SHA256_H
#define SHA256_H

#include "sha256constants.h"

/** Type used to represent a byte. */
typedef unsigned char byte;

/** Type used to represent a 64-bit value. */
typedef unsigned long word64;

/** Number of bits in a byte. */
#define BBITS 8

/** Size of an input block in bytes. */
#define BLOCK_SIZE 64

/** Size of the hash, in words. */
#define HASH_WORDS 8

/** State of the SHA256 algorithm, including bytes of input data
    waiting to be hashed. */
typedef struct {
  /** Input data not yet hashed. */
  byte pending[ BLOCK_SIZE ];

  /** Number of byes currently in the pending array. */
  int pcount;

  // Add any fields you need.
  // ...
  /** Keeps track of the total length */
  unsigned long long length;

  /** Current hash value. */
  word h[ HASH_WORDS ];
} SHAState;

/**
    The rotate function is responsible for rotating a val by the given number of bits to the right
    @param val The value being rotated
    @param bits The number of bits its being rotated by
*/
word rotate(word val, int bits);
/**
    This function computes the functionality of the E0() function by the SHA256 algorithm
    @param a The first 32 bit word evaluated in the E0 functionality
    @param b The second 32 bit word evaluated in the E0 functionality
    @param c The third 32 bit word evaluated in the E0 functionality
    @return word computed from the result of the E0 functionality
*/
word Sigma0(word a);
/**
    This function computes the functionality of the E1() function by the SHA256 algorithm
    @param a The first 32 bit word evaluated in the E1 functionality
    @param b The second 32 bit word evaluated in the E1 functionality
    @param c The third 32 bit word evaluated in the E1 functionality
    @return word computed from the result of the E1 functionality
*/
word Sigma1(word e);
/**
    This function computes the functionality of the Ch() function by the SHA256 algorithm
    @param a The first 32 bit word evaluated in the Ch computation
    @param b The second 32 bit word evaluated in the Ch computation
    @param c The third 32 bit word evaluated in the Ma computation
    @return word computed from the result of the Ma computation
*/
word ChFunction(word e, word f, word g);
/**
    This function computes the functionality of the Ma() function by the SHA256 algorithm
    @param a The first 32 bit word evaluated in the Ma computation
    @param b The second 32 bit word evaluated in the Ma computation
    @param c The third 32 bit word evaluated in the Ma computation
    @return word computed from the result of the Ma computation
*/
word MaFunction(word a, word b, word c);
/**
    The makeState method is responsible for dynamically allocating memory to the SHAState and
    returning a pointer to it. It also initializes its fields
    @return pointer to the SHAState made.
*/
SHAState *makeState();
/**
    This method is responsible for freeing the dynamically allocated SHAState
    @param state A pointer to the SHAState that needs to be freed
*/
void freeState( SHAState *state);
/**
    The extendMessage function is responsible for extending a given 64-byte block
    stored in an array and store it in a 64-word array.
    @param pending A block of 64 bytes
    @param w The extended block that stores a 64-elemeent word array
*/
void extendMessage(byte const pending[BLOCK_SIZE], word w[BLOCK_SIZE]);
/**
    The compression is the SHA256 compression function and is responsible for processing 64 byte blocks in the pending state array
    and then updating the hash state depending on the message. It is used by both update() and digest() function.
    @param state A pointer to the SHAState that is being updated in the compression
*/
void compression(SHAState *state);
/**
    The update function is responsible for taking input data and puts them into 64-byte blocks 
    and compresses them. It is called when new input is needed for processing. 
    @param state A pointer to the state that is being updated by the function
    @param data The input data that is to be processed. Comes in an array of bytes
    @param len The number of bytes in the input data byte array.
*/
void update(SHAState *state, const byte data[], int len);
/**
    The digest method is responsible for adding padding to input and copying the procesed hash values to an array
    @param state A pointer to the SHAState of the SHA256 algorithm
    @param hash The array that is used to store the final has values computed from the digest functionality
*/
void digest(SHAState *state, word hash[HASH_WORDS]);
#endif
