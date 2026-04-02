//
//  Copyright 2026 Andrin Azzola
//

#define _GNU_SOURCE

#ifndef _Nullable
#define _Nullable
#endif

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"
#include "csvtools.h"

#define PAGE_SIZE 4096

size_t csv_parse(FILE* file, struct sstop **stops, size_t *bufsize, int *err);


int main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("error");
        exit(1);
    }

    FILE* csv_fd = fopen(argv[1], "r");
    if (!csv_fd) {
        printf("error");
        exit(1);
    }

    csv_header_t csv_header;
    init_csv_line(&csv_header, 5);

    int err = NO_ERROR;

    csv_iterate(csv_fd, &csv_header, 5, &err);

    csv_line csv_line;
    init_csv_line(&csv_line, 5);

    struct sstop stop;

    while (csv_iterate(csv_fd, &csv_line, 5, &err)) {
        if (err) {
            continue;
        }
        if (!parse_stop_from_line(&csv_line, &stop)) {
            if (strstr(stop.name, argv[2])) {
                printf("%s\n", stop.name);
            }
        }
    }

    free(csv_line.buf.str.str);
    free(csv_line.fields);

    free(csv_header.buf.str.str);
    free(csv_header.fields);

    fclose(csv_fd);


    return 0;
}




