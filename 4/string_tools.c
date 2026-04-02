//
// Copyright (c) 2025 Andrin Azzola. All rights reserved
//

#include "string_tools.h"
#include <string.h>


#define CHAR_TO_LOWER 32;
#define CHAR_TO_UPPER 32;

bool isPalindrome(const char* palindrome) {
    const size_t len = strlen(palindrome);

    for (size_t i = 0; i < len/2; i++) {
        if (palindrome[i] != palindrome[len-i-1]) {
            return false;
        }
    }
    return true;
}

void stringToUpper(char* str) {
    for (size_t i = 0; str[i]; i++) {
        if (str[i] >= 'a' && str[i] <= 'z') {
            str[i] = str[i] - CHAR_TO_UPPER;
        }
    }
}

void stringToLower(char* str) {
    for (size_t i = 0; str[i]; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] = str[i] + CHAR_TO_LOWER;
        }
    }
}

void stringReverse(const char* str, char* reverse) {
    size_t index = 0;
    const size_t len = strlen(str);
    for (size_t i = len; i; i--) {
        reverse[index] = str[i-1];
        index++;
    }
    reverse[len] = '\0';
}
