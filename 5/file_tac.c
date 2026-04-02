//
// Copyright Andrin Azzola, 2025
//

// I'll put this here for good measure `fopen`, `fclose`, `malloc`, `free`

#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define FORWARD (1)
#define BACKWARD (-1)

#define BUFFER_SIZE 2048

char* walk_backwards_until_(char* base, const char* limit, char delimiter);

void process_file(char* file, size_t f_size);

int main(const int argc, char *argv[]) {
    if (argc < 2) {
        printf("[!] Error: provide input files\n");
        exit(1);
    }

    struct stat file_info;

    for (int i = 1; i < argc; i++) {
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

        process_file(mapped_file, file_info.st_size);

        munmap(mapped_file, file_info.st_size);
        close(fd);
    }


    return 0;
}

void process_file(char *file, size_t f_size) {
    char* end = file + f_size;
    while (end != file) {
        char * line_end = walk_backwards_until_(end -1, file, '\n');
        if (* line_end == '\n') {
            write(STDOUT_FILENO, line_end + 1, end - line_end -1);
            write(STDOUT_FILENO, "\n", 1);
            end = line_end;
        } else {
            write(STDOUT_FILENO, line_end, end - line_end);
            break;
        }
    }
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
