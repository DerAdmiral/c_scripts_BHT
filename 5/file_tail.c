//
// Copyright Andrin Azzola, 2025
//

// I'll put this here for good measure `fopen`, `fclose`, `malloc`, `free`

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <limits.h>
#include <unistd.h>
#include <sys/stat.h>
#include <stdint.h>

#define FORWARD (1)
#define BACKWARD (-1)


#define BUFFER_SIZE 2048

char* walk_backwards_until_(char* base, const char* limit, char delimiter);

void process_file(char* file, size_t f_size, int64_t n_lines);

int64_t get_nlines(const char* nlines);

int main(const int argc, char *argv[]) {
    if (argc < 2) {
        printf("[!] Error: provide proper arguments\n");
        exit(1);
    }

    struct stat file_info;

    const int64_t n_lines = argc == 2 ? 5 : get_nlines(argv[1]);

    for (int i = argc == 2? 1 : 2; i < argc; i++) {
        const int fd = open(argv[i], O_RDONLY);

        if (fd < 0) {
            printf("[!] Error: file %s couldnt be opened", argv[i]);
            close(fd);
            exit(1);
        }

        if (fstat(fd, &file_info) == -1) {
            printf("[!] Error: couldnt retrieve file stats and programmer was too lazy, to code back up :)");
            close(fd);
            exit(1);
        }

        if (!file_info.st_size) {
            close(fd);
            continue;
        }

        if (!S_ISREG(file_info.st_mode)) {
            printf("[!] Error: files is not a regular file and makes no sense in this context");
            close(fd);
            exit(1);
        }

        void* mapped_file = mmap(NULL, file_info.st_size, PROT_READ, MAP_PRIVATE, fd, 0);

        if (mapped_file == MAP_FAILED) {
            printf("[!] Error: couldnt map file %s\n", argv[i]);
            close(fd);
            exit(1);
        }

        process_file(mapped_file, file_info.st_size, n_lines);

        munmap(mapped_file, file_info.st_size);
        close(fd);
    }


    return 0;
}

void process_file(char *file, size_t f_size, const int64_t n_lines) {
    if (!n_lines) {
        return;
    }
    char* end = file + f_size;
    char* start = end;
    int64_t lines_encountered = 0;
    while (start != file) {
        start = walk_backwards_until_(start -1, file, '\n');
        lines_encountered++;
        if (lines_encountered == n_lines && start != file) {
            write(STDOUT_FILENO, start+1, end - start);
            return;
        }
    }
    write(STDOUT_FILENO, start, end - start);
}

char* walk_backwards_until_(char* base, const char* limit, char delimiter) {
    char* wanderer = base;

    while (wanderer != limit) {
        if (*wanderer == delimiter) {
            break;
        }
        wanderer += BACKWARD;
    }
    return wanderer;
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
