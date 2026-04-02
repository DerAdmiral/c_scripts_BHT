//
// Copyright Andrin Azzola 2025, all rights reserved
//

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define BUF_SIZE (4*1024)

#define chunkread(s) (fread(chunk, 1, BUF_SIZE, s))
#define chunkcopy(t, size) (fwrite(chunk, 1, (size), (t)))


char chunk[BUF_SIZE];

int main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("[!] Error: invalid arguments");
        exit(1);
    }

    FILE* source;
    if ((source = fopen(argv[1], "r")) == NULL) {
        printf("[!] Error: Somethings wrong with the source file");
        exit(1);
    }

    FILE* target;
    if ((target = fopen(argv[2], "w")) == NULL) {
        printf("[!] Error: Somethings wrong with the target file");
        exit(1);
    }

    size_t readsize = 0;

    while (!feof(source)) {
        readsize = chunkread(source);
        chunkcopy(target, readsize);
    }

    fclose(source);
    fclose(target);
}
