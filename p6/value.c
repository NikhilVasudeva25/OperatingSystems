/**
    @file file.c
    @author Nikhil Vasudeva (nvasude4)
    This file contains structs and their respective methods to represent a type of Value
    for Integers, Floats, and Strings. Each of these struct Values will be represented as the
    value in the trie map that we are creating, meaning that the value of keys can be an 
    Integer, Float, or String, but represented through a Value struct. 
*/

#include "value.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

/** Represents buffer size for Strings */
#define BUFFERSIZE 1024
/** Buffer size for integer to make sure no extra space after */
#define BUFFERINTEGER 2
/** Size of null terminator plus two quotes - used for StrinvValue */
#define NULLANDQUOTES 3

/** Type used to represent a subclass of Value that holds an integer. */
typedef struct {
    // Superclass fields.
    char *(*toString)( Value const *v );
    bool (*plus)( Value *v, Value const *x );
    void (*destroy)( Value *v );

    // Subclass fields.
    int val;
} IntegerValue;

/** Type used to represent a subclass of Value that holds a double */
typedef struct {
    // Superclass fields
    char *(*toString)(Value const *v);
    bool (*plus)(Value *v, Value const *x);
    void (*destroy)(Value *v);
    // Subclass fields for double
    double val;
} DoubleValue;

/** Type used to represent a subclass of Value that holds a String*/
typedef struct {
    // Superclass fields.
    char *(*toString)( Value const *v );
    bool (*plus)( Value *v, Value const *x );
    void (*destroy)( Value *v );

    // Subclass fields.
    char *val;
} StringValue;

/** Maximum length of a 32-bit integer as a string. */
#define INTEGER_LENGTH 11

/** This is the maximum number of characters I could get from a double value,
    printed with %f. */
#define DOUBLE_LENGTH 317

/**
    Helper method that functions as a toString for an integer
    @param v A pointer to the value being printed
    @return the string value of v
*/
static char *integerToString( Value const *v )
{
    // Get v as a pointer to the subclass struct.
    IntegerValue *this = (IntegerValue *) v;

    // Convert to a dynamically allocated string.
    char *str = (char *) malloc( INTEGER_LENGTH + 1 );
    sprintf( str, "%d", this->val );
    return str;
}
/**
    Helper method that adds two integer values together
    @param v A pointer to the value that is being added to 
    @param v A pointer to the value that is being added to v
    @return true if operation was successful and false otherwise
*/
static bool integerPlus( Value *v, Value const *x )
{
    // We can use a function pointer to make sure x is also an
    // integrer.
    if ( x->toString != integerToString ) {
        return false;
    }
    // Get the parameters as IntegerValue poitners.
    IntegerValue *this = (IntegerValue *) v;
    IntegerValue *that = (IntegerValue *) x;

    // Add the value in x to v.
    this->val += that->val;
    return true;
}

/**
    Helper method used to free pointer to integer value v
    @param v A pointer to the integer value being used
*/
static void integerDestroy( Value *v )
{
    // All the memory for an integer is in one big block.
    free( v );
}

/**
    This method is responsible for parsing a string value into an integer
    @param The string that is being parsed into an IntegerValue
    @return Value that represents an integer
*/
Value *parseInteger( char const *str )
{
    // Try to parse an integer from str.  The buffer is to make sure
    // there's no extra, non-space characters after the integer value.
    int ival;
    char buffer[ BUFFERINTEGER ];
    sscanf( str, "%d%1s", &ival, buffer );
    if ( sscanf( str, "%d%1s", &ival, buffer ) != 1 ) {
        return NULL;
    }
    // Make a new instance of an integer value.
    IntegerValue *temp = (IntegerValue *) malloc( sizeof( IntegerValue ) );
    temp->destroy = integerDestroy;
    temp->val = ival;
    temp->toString = integerToString;
    temp->plus = integerPlus;

    // Return as a pointer to the superclass.
    return (Value *)temp;
}

/**
    Helper method that functions as a toString for a double
    @param v A pointer to the value being printed
    @return the string value of v
*/
static char *doubleToString( Value const *v ) 
{
    // Get v as a pointer to the subclass struct.
    DoubleValue *temp = (DoubleValue *) v;

    // Convert to a dynamically allocated string.
    char *str = (char *) malloc( DOUBLE_LENGTH + 1 );
    sprintf( str, "%f", temp->val );
    return str;
}

/**
    Helper method that adds two double values together
    @param v A pointer to the value that is being added to 
    @param v A pointer to the value that is being added to v
    @return true if operation was successful and false otherwise
*/
static bool doublePlus( Value *v, Value const *x ) 
{
    // See if both values are doubles
    if (x->toString != doubleToString) {
        return false;
    }
    // Cast to DoubleValue
    DoubleValue *temp1 = (DoubleValue *)v;
    DoubleValue *temp2 = (DoubleValue *)x;

    // Add the values together
    temp1->val += temp2->val;
    return true;
}

/**
    Helper method used to free pointer to double value v
    @param v A pointer to the double value being used
*/
static void doubleDestroy( Value *v ) 
{
    // Free the DoubleValue instance
    free(v);
}

/**
    This method is responsible for parsing a string value into a double
    @param The string that is being parsed into an DoubleValue
    @return Value that represents a double
*/
Value *parseDouble( char const *str ) 
{
    // Buffer for double
    char buffer;
    double dval;

    // If a value was not scanned return NULL
    if(sscanf(str, " %lf %c", &dval, &buffer) == 1) {
        // Dynamically Allocate space for DoubleValue
        DoubleValue *temp = (DoubleValue *)malloc(sizeof(DoubleValue));
        // Initialize struct's methods and fields
        temp->destroy = doubleDestroy;
        temp->val = dval;
        temp->toString = doubleToString;
        temp->plus = doublePlus;

        // Return as pointer to the superclass
        return (Value *)temp;
    }
    else {
        return NULL;
    }
}

/**
    Helper method that functions as a toString for a String
    @param v A pointer to the value being printed
    @return the string value of v
*/
static char *stringToString( Value const *v ) 
{
    // Create temp StringValue to hold v
    StringValue *temp = (StringValue *) v;
    // Length of temp
    int length = strlen(temp->val); 
    // Add quotes and terminator during allocation
    char *str = malloc(length + NULLANDQUOTES);
    sprintf(str, "\"%s\"", temp->val);
    return str;
}

/**
    This is a helper function that is responsible for concatenating two string values
    @param v A pointer to the value being appended to
    @param x A pointer to the value being appeneded
    @return true if operation was successful
*/
static bool stringPlus( Value *v, Value const *x ) 
{
    StringValue *temp1 = (StringValue *) v;
    StringValue *temp2 = (StringValue *) x;
    // Make sure x also has equivalent toString
    if (x->toString != stringToString) {
        return false; 
    }
    // Reallocate memory to contain space for both temp1 and temp2 values and null terminator
    char *n = realloc(temp1->val, strlen(temp1->val) + strlen(temp2->val) + 1);
    // Concatenate strings
    strcat(n, temp2->val);
    // Set to new value
    temp1->val = n;
    return true;
}
/**
    Helper method used to free pointer to string value v
    @param v A pointer to the string value being used
*/
static void stringDestroy( Value *v ) 
{
    StringValue *temp = (StringValue *) v;
    free(temp->val);
    free(temp);
}


/**
    This method is responsible for parsing a string value into a Value
    @param The string that is being parsed into an Value
    @return Value that represents a string
*/
Value *parseString( char const *str ) 
{
    // Buffer for String (1024 character string)
    char buffer[BUFFERSIZE] = "";
    const char *temp = str;
    // Skip lead white space
    while (isspace((unsigned char)*temp)) {
        temp++;
    }
    // If temp is equal to quotes
    if (*temp == '"') {
      // Go over quote
      temp++;
      int idx = 0;
      // Copy temp into buffer
      while (idx < BUFFERSIZE - 1 && *temp != '"' && *temp != '\0') { 
          buffer[idx] = *temp;
          idx++;
          temp++;
      }
      // Check for closing quote of the string
      if (*temp == '"' && idx < BUFFERSIZE) { 
          // Set last idx of buffer to terminator
          buffer[idx] = '\0';
          // Dynamically allocate a StringValue
          StringValue *v = (StringValue *)malloc(sizeof(StringValue));
          v->val = malloc(strlen(buffer) + 1);
          // Copy the string plus the null terminator 
          strcpy(v->val, buffer);
          v->destroy = stringDestroy;
          v->toString = stringToString;
          v->plus = stringPlus;
          return (Value *)v;
      }
    }
    // Null is returned if parse failed
    return NULL; 
}


