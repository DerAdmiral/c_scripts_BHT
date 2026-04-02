// Copyright (c) 2025 Andrin Azzola. All Rights Reserved.

#include <stddef.h>
#include <stdint.h>
#include <unistd.h>
#include <string.h>

#include "numeral_systems.h"

#define N_AS_CHAR 48
#define CHAR_AS_N -(N_AS_CHAR)

#define BINARY 2
#define OCTAL 8
#define HEXADECIMAL 16

const char* ermsg = "Dieses Zahlensystem wird nicht unterstützt.";

struct __converted {
    const char* repr;
    size_t length;
};

typedef struct __converted aschar;

typedef struct __base_suffix {
    char* suffix;
    size_t length;
} bsuffix;



const aschar base2[] = {
    {"0", 1},
    {"1", 1},
};

const aschar base8[] = {
    {"0", 1},
    {"1", 1},
    {"2", 1},
    {"3", 1},
    {"4", 1},
    {"5", 1},
    {"6", 1},
    {"7", 1},
};

aschar base16[] = {
    {"0", 1},
    {"1", 1},
    {"2", 1},
    {"3", 1},
    {"4", 1},
    {"5", 1},
    {"6", 1},
    {"7", 1},
    {"8", 1},
    {"9", 1},
    {"A", 1},
    {"B", 1},
    {"C", 1},
    {"D", 1},
    {"E", 1},
    {"F", 1},
};

void __print_in_base_n(uint64_t n, uint64_t base, bsuffix suffix, const aschar ctable[]) {
    uint64_t _n = n;
    aschar char_repr;
    write(STDOUT_FILENO, suffix.suffix, suffix.length);
    do {
        char_repr = ctable[_n % base];
        write(STDOUT_FILENO, char_repr.repr, char_repr.length);
    } while ((_n = (_n / base)) != 0);
}


void print_as_binary(uint64_t n) {
    __print_in_base_n(n, BINARY, (bsuffix){"0b", 2}, base2);
}

void print_as_octal(uint64_t n) {
    __print_in_base_n(n, OCTAL, (bsuffix){"0o", 2}, base8);
}

void print_as_hex(uint64_t n) {
__print_in_base_n(n, HEXADECIMAL, (bsuffix){"0x", 2}, base16);
}

void print_in_numeral_system(uint64_t n, char base) {
    switch (base) {
        case 'b': {
            print_as_binary(n);
            break;
        }
        case 'o': {
            print_as_octal(n);
            break;
        }
        case 'x': {
            print_as_hex(n);
            break;
        }
        default:
        write(STDOUT_FILENO, ermsg, strlen(ermsg));
    }
}
