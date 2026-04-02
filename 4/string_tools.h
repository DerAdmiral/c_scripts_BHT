//
// Copyright (c) 2025 Andrin Azzola. All rights reserved
//

#include <stdbool.h>

#ifndef STRING_TOOLS_H_
#define STRING_TOOLS_H_


/*
 *  checks if a given string is a palindrome
 *
 *  Arguments
 *      *palindrome the string to check
 *
 *  Returns
 *      true if *palindrome is a palindrome
 *      false if *palindrome is not a palindrome
 */
bool isPalindrome(const char *palindrome);


/*
 *  Reverses a string
 *
 *  Arguments
 *      str the string to be reversed
 *      reverse a pointer to an array where the reversed version of str is stored
 *
 *
 */

void stringReverse(const char* str, char* reverse);


/*
 *  Turns all upper case ascii chars to lower case (mutates string in place)
 *
 *  Arguments
 *    str ascii string to be turned to lower case (mutated in place)
 *
 *
 */

void stringToLower(char* str);

/*
 *  Turns all lower case ascii chars to upper case (mutates string in place)
 *
 *  Arguments
 *    str ascii string to be turned to upper case (mutated in place)
 *
 *
 */

void stringToUpper(char* str);

#endif  // STRING_TOOLS_H_
