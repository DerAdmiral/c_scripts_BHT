//
// Copyright Andrin Azzola 22.12.25. All rights reserved
//

#define _GNU_SOURCE

#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>


#define nullptr NULL

void process_file(const char* path);

int main(const int argc, char* argv[]) {
    if (argc < 2) {
        printf("[!] Error: specify files to print");
        exit(1);
    }

    for (int i = 1; i < argc; i++) {
        process_file(argv[i]);
    }

    return 0;
}

void process_file(const char* path) {
    FILE* file;
    if ((file = fopen(path, "r")) == NULL) {
        printf("[!] Error: can't open file");
        exit(1);
    }

    ssize_t line_length;
    char *lineptr = nullptr;

    size_t buf_size = 0;

    // fgets
    while ((line_length = getline(&lineptr, &buf_size, file)) != -1) {
        write(STDOUT_FILENO, lineptr, line_length);
    }

    free(lineptr);
    fclose(file);
}
