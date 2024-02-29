/**
    @file check.h
    @author Nikhil Vasudeva (nvasude4)
    This is the header for the for the check.c file
 */

#include <stdbool.h>
/**
    Adds the value of a and b and stores the answer in *result pointer
    @param result Pointer to the result of the arithmetic addition between a and b
    @param a The first value being added
    @param b The second value being added
    @return bool value dictating true if there was no overflow in the addition and false if there was
*/
bool add(long *result, long a, long b);
/**
    Substract the value of b from a and stores the result in the *result pointer
    @param result Pointer to the result from the substraction between a and b
    @param a Value that will be used in the substraction operation
    @param b Value that will be substract from "a" in the operation
    @return bool value dictating true if there was no overflow in the subtraction and false if there was
*/
bool subtract(long *result, long a, long b);
/**
    Multiplies values a and b and stores the result in the *result pointer
    @param result Pointer to result from multiplying a and b
    @param a The first value being multiplied
    @param b The second value being multiplied
    @return boolean value dictating if operation was successful or if overflow occured
*/
bool multiply(long *result, long a, long b);
/**
    Divdes value a by b and stores the result in the *result pointer
    @param result The result of dividing a by b
    @param a The dividend in the division operation
    @param b The divisor in the division operation
    @return boolean value dictating whether operation was successful or overflow/divide-by-zero has occured
*/
bool divide(long *result, long a, long b);