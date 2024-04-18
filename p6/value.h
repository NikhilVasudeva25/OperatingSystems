/**
    @file value.h
    @author Nikhil Vasudeva (nvasude4)
    This file is the header for value.c
*/
#ifndef VALUE_H
#define VALUE_H

#include <stdbool.h>
/** Give a short name to the Value struct defined below. */
typedef struct ValueStruct Value;

/** Abstract type used to represent an arbitrary value. All Values
    support four basic operations. */
struct ValueStruct {
  /** Convert the given value to a dynamically allocated string.
      @param v Pointer to the value object to string-ify.
      @return dynamically allocated strign representation for v. */
  char *(*toString)( Value const *v );
  
  /** Subclass-specific behavior performing a += operation, adding
      two different values of the same type.
      @param v Pointer to the value we're modifying (adding to).
      @param x Pointer to the value we're adding to v.
      @return true if the types of v and x permit addition. */
  bool (*plus)( Value *v, Value const *x );
  
  /** Free any memory used to store this value.
      @param v Pointer to the value object to free. */
  void (*destroy)( Value *v );
};

/** Parse the given strign as an integer and create a dynamically allocated
    instance of Value for it.
    @param str string to parse as an integer.
    @return new value or NULL if str can't be parsed as an integer. */
Value *parseInteger( char const *str );
/**
  This method is responsible for parsing a string value into a double
  @param The string that is being parsed into an DoubleValue
  @return Value that represents a double
*/
Value *parseDouble( char const *str ) ;
/**
  This method is responsible for parsing a string value into a Value
  @param The string that is being parsed into an Value
  @return Value that represents a string
*/
Value *parseString( char const *str );

#endif
