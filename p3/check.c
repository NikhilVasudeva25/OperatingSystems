/**
    @file check.c 
    @author Nikhil Vasudeva (nvasude4)
    This class is responsible for the +,-,*,/ arithmetic operations for signed long values.
    It properly checks for overflow operations and division by zero
 */

#include "check.h"
#include <limits.h>

/**
    Adds the value of a and b and stores the answer in *result pointer
    @param result Pointer to the result of the arithmetic addition between a and b
    @param a The first value being added
    @param b The second value being added
    @return bool value dictating true if there was no overflow in the addition and false if there was
*/
bool add(long *result, long a, long b) 
{
    // Checks for overflow cases
    if((a > 0 && b > LONG_MAX - a) || (a < 0 && b < LONG_MIN - a)) {
        return false;
    }
    // Adds a and b and stores in result
    *result = a + b;
    return true;
}
/**
    Substract the value of b from a and stores the result in the *result pointer
    @param result Pointer to the result from the substraction between a and b
    @param a Value that will be used in the substraction operation
    @param b Value that will be substract from "a" in the operation
    @return bool value dictating true if there was no overflow in the subtraction and false if there was
*/
bool subtract(long *result, long a, long b) 
{
    // Checks for overflow cases
    if((b <= 0 && a > LONG_MIN + b) || (b > 0 && a < LONG_MIN + b)) {
        return false;
    }
    // Substract b from a and stores in *result
    *result = a - b;
    return true;
}

/**
    Multiplies values a and b and stores the result in the *result pointer
    @param result Pointer to result from multiplying a and b
    @param a The first value being multiplied
    @param b The second value being multiplied
    @return boolean value dictating if operation was successful or if overflow occured
*/
bool multiply(long *result, long a, long b) 
{
    // Case for when both a and b are positive
    if(a > 0 && b > 0) {
        long temp = LONG_MAX / b;
        // Checks for overflow
        if(a > temp) {
            return false;
        }
    }
    // Case for when both and b are negative
    else if(b < 0 && a < 0) {
        long temp = LONG_MAX / b;
        // Checks for overflow
        if(a < temp) {
            return false;
        }
    }
    // Case for when one variable is positive and the other is negative
    else if((a > 0 && b < 0) || (a < 0 && b > 0)) {
        long temp1 = 0;
        long temp2 = 0;
        // If a is positive
        if(a >= 0) {
            temp1 = a;
        }
        // If a is negative
        else {
            temp2 = -a;
        }
        // If b is positive
        if(b >= 0) {
            temp1 = b;
        }
        // If b is negative
        else {
            temp2 = -b;
        }
        // Overflow case
        if(temp1 > LONG_MAX / temp2) {
            return false;
        }
    }
    // Multiples a and b and stores in result pointer
    *result = a * b;
    return true;

}

/**
    Divdes value a by b and stores the result in the *result pointer
    @param result The result of dividing a by b
    @param a The dividend in the division operation
    @param b The divisor in the division operation
    @return boolean value dictating whether operation was successful or overflow/divide-by-zero has occured 
*/
bool divide(long *result, long a, long b) 
{
    // Divide by zero case
    if(b == 0) {
        return false;
    }
    // Overflow case
    if(a == LONG_MIN && b == -1) {
        return false;
    }
    // Divides a by b and stores in result pointer
    *result = a / b;
    return true;
}

