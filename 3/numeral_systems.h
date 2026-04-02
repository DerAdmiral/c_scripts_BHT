#ifndef NUMERAL_SYSTEMS_H_
#define NUMERAL_SYSTEMS_H_
// Copyright (c) 2025 Andrin Azzola. All Rights Reserved.

#include <stdint.h>

// n is the number to be converted

void print_as_binary(uint64_t n);
void print_as_octal(uint64_t n);
void print_as_hex(uint64_t n);

// n is again the number to be converted

void print_in_numeral_system(uint64_t n, char base);

#endif  // NUMERAL_SYSTEMS_H_
