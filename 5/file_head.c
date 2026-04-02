//
// Copyright 2025. Andrin Azzola
//

#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <unistd.h>

int64_t get_nlines(const char* nlines);

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("[!] Error: insufficient arguments\n");
        exit(1);
    }
    int file_arg = argc == 2 ? 1:2;

    int64_t n_lines = argc == 2? 5 : get_nlines(argv[1]);

    FILE *file = fopen(argv[file_arg], "r");

    if (file == NULL) {
        printf("[!] Error: could not open file %s\n", argv[file_arg]);
        exit(1);
    }

    size_t bufsize = 0;
    char* lineptr;
    ssize_t line_length = 0;

    // fgets
    while (n_lines && (line_length = getline(&lineptr, &bufsize, file)) != -1) {
        write(STDOUT_FILENO, lineptr, line_length);
        n_lines--;
    }

    fclose(file);
    return 0;
}


int64_t get_nlines(const char* nlines) {
    if (!*nlines) {
        printf("[!] Provide valid amount of lines");
        exit(1);
    }

    char* end = NULL;

    const int64_t n_lines = strtol(nlines, &end, 10);

    if (!n_lines && (end == nlines)) {
        printf("[!] Provide valid value for number of lines");
        exit(1);
    }

    if ((n_lines == LONG_MIN && errno == ERANGE) || (n_lines == LONG_MAX && errno == ERANGE)) {
        printf("[!] Error: Over-/ Underflow detected!");
        exit(1);
    }

    return labs(n_lines);
}
