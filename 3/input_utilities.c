// Copyright (c) 2025 Andrin Azzola. All Rights Reserved.

#include <stddef.h>
#include <stdio.h>
#include <stdint.h>
#include <unistd.h>

#include "input_utilities.h"

#define ACCEPTED 1
#define DECLINED 0
#define NEITHER 2
#define IS_NUMBER_UPPER 57
#define IS_NUMBER_LOWER 48


#define INRANGE(c, inf, sup) ((inf) <= (c) && (c) <=(sup))
#define is_ascii_number(c) (INRANGE((c), IS_NUMBER_LOWER, IS_NUMBER_UPPER))
#define is_string_end(c) ((c) == 0x0a || (c) == '\0')

#define INPUT_SIZE 256

char prompt[] = "Eingabe: ";
char invalid_input[] = "Ungueltige Eingabe\n";
char confirmation[] = "ist das korrekt? (j/n) ";

void __clear(void) {
    while (getc(stdin) != '\n') {
        continue;
    }
}

int confirm(char* output, char accept, char decline) {
    char uchoice;
    puts(output);
    uchoice = getc(stdin);
    __clear();
    return uchoice == accept ? ACCEPTED : (uchoice == decline ? DECLINED : NEITHER);
}

int chck_all_digit(void* input) {
    char* input_str = (char *) input;
    for (size_t indx = 0; !is_string_end(input_str[indx]); indx++) {
        if (!(input_str[indx] >= '0' && input_str[indx] <='9')) {
            return 0;
        }
    }
    return (is_string_end(input_str[0]) ? 0 : 1);
}

int chck_input(void* input, int verify(void*), char* ermsg, size_t msg_length) {
    if (!verify(input)) {
        write(STDOUT_FILENO, ermsg, msg_length);
        return 0;
    }
    return 1;
}

uint64_t __read_number() {
    char input[INPUT_SIZE];
    uint64_t number = 0;
    do {
        write(STDOUT_FILENO, prompt, sizeof(prompt));
        fgets(input, INPUT_SIZE, stdin);
    }while (!chck_input((void*) input, chck_all_digit, invalid_input, sizeof(invalid_input)));
    sscanf(input, "%lu", &number);
    return number;
}

uint64_t read_number() {
    uint64_t number;

    do {
        number = __read_number();
        printf("Die folgende Zahl wurde eingeben: %lu\n", number);
    }while (confirm(confirmation, 'j', 'n') != ACCEPTED);

    return number;
}

