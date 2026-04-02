//
// Copyright (c) 2025 Andrin Azzola. All rights reserved
//

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

int isPalindrome(const char* palindrome) {
    const size_t len = strlen(palindrome) - 1;  // compensate the \n at the end of the string

    for (size_t i = 0; i < len/2; i++) {
        if (palindrome[i] != palindrome[len-i-1]) {
            return 0;
        }
    }
    return 1;
}


int main(void) {
    char palindrome[256];
    printf("Bitte geben sie ein Wort ein > ");
    fgets(palindrome, sizeof(palindrome), stdin);
    switch (isPalindrome(palindrome)) {
        case  1:
            printf("Die Eingabe ist ein Palindrom");
            exit(1);
        case 2:
            __attribute__((fallthrough));
        default:
            printf("KEIN Palindrom erkannt");
            exit(0);
    }
}
