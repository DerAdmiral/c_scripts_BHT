//
//  Copyright 2026 Andrin Azzola
//

#define _GNU_SOURCE

#ifndef _Nullable
#define _Nullable
#endif

#include <errno.h>
#include <fcntl.h>
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "types.h"

#define PAGE_SIZE 4096

typedef  char* c_str;

struct str {
    char* str;
    size_t len;
};



typedef struct str field_t;

typedef struct {
    field_t* fields;
    size_t num_fields;
} csv_line;

enum PARSEERR {
    PARTITION_OVERFLOW = 2,
    LINE_IS_EMPTY = 1,
    NO_ERROR = 0,
    LINE_IS_NULL = -1,
    LINE_IS_COMPROMISED = -2,
    TABLE_STREAM_IS_NULL = -3,
    UNCLEAR_TARGET_BUFFER_STATE = -4,
    BUFSIZE_REPORT_IS_NULL = -5,
    FAILED_TO_ALLOCATE = -6
};

size_t partition_csv_line(char* line, char delimiter, int *err, field_t* fields, size_t max_partitions);

int parse_stop_from_line(csv_line* line, struct sstop* sstop);

char* walk_line_until_(const char* base, char delimiter);

size_t csv_iterate(FILE* file, struct sstop **stops);

size_t csv_parse(FILE* file, struct sstop **stops, size_t *bufsize, int _Nullable *err);

int main(int argc, char* argv[]) {
    if (argc != 2) {
        exit(1);
    }

    FILE* csv_fd = fopen(argv[1], "r");
    if (!csv_fd) {
        exit(1);
    }

    struct sstop *stops;
    size_t bufsize;

    size_t parsed = csv_parse(csv_fd, &stops, &bufsize, NULL);

    printf("%ld\n", parsed);

    return 0;
}

size_t csv_parse(FILE* file, struct sstop **stops, size_t *bufsize, int _Nullable *err) {
    size_t lines_parsed = 0;

    // sanity checks
    if (!file) {
        if (err) *err = TABLE_STREAM_IS_NULL;
        return lines_parsed;
    }

    if (!bufsize) {
        if (err) *err = BUFSIZE_REPORT_IS_NULL;
        return lines_parsed;
    }

    if (!stops) {
        if (err) *err = -6;
        return lines_parsed;
    }

    if ((*stops = malloc(PAGE_SIZE)) == NULL) {
        if (err) *err = FAILED_TO_ALLOCATE;
        return lines_parsed;
    }

    *bufsize = PAGE_SIZE;

    size_t line_length;
    char* line = NULL;
    size_t line_buffer_size = 0;

    // parse header
    if ((line_length = getline(&line, &line_buffer_size, file)) == (size_t) -1) {
        if (err) *err = LINE_IS_EMPTY;
        return lines_parsed;
    }

    size_t num_fields = partition_csv_line(line, ',', NULL, NULL, SIZE_MAX);

    csv_line csv_line;
    field_t fields[5];
    void* temp_stops;
    struct sstop stop;

    while ((line_length = getline(&line, &line_buffer_size, file)) != (size_t) -1) {
        if (partition_csv_line(line, ',', err, fields, num_fields) != num_fields) {
            continue;
        }

        csv_line.fields = fields;
        csv_line.num_fields = num_fields;
        if (parse_stop_from_line(&csv_line, &stop) == -1) {
            continue;
        }

        if (*bufsize - sizeof(struct sstop) * lines_parsed > sizeof (struct sstop)) {
            (*stops)[lines_parsed] = stop;
        } else {
            if ((temp_stops = realloc(*stops, *bufsize + PAGE_SIZE/2)) == NULL) {
                if (err) *err = FAILED_TO_ALLOCATE;
                return lines_parsed;
            }
            *bufsize = *bufsize + PAGE_SIZE/2;
            *stops = temp_stops;
            (*stops)[lines_parsed] = stop;
        }
        lines_parsed++;
    }

    if (line) free(line);

    return lines_parsed;
}

size_t partition_csv_line(char* line, const char delimiter,
    int _Nullable *err, field_t* _Nullable fields, size_t max_partitions) {
    char *field_end = line;
    char *field_start = line;

    size_t partition_count = 0;

    if (!line) {  // checking if line is not NULL
        if (err) *err = LINE_IS_NULL;
        return partition_count;
    }

    if (!(*line)) {  // checking if lines points to \0 => this should not be in a textfile
        if (err) *err = LINE_IS_COMPROMISED;
        return partition_count;
    }

    if (*line == '\n') {
        if (err) *err = LINE_IS_EMPTY;
        return partition_count;
    }

    while (*field_end != '\n' && *field_end != '\0') {  // second case for compatibility reasons with C strings
        field_end = walk_line_until_(field_end, delimiter);
        *field_end = '\0';
        if (fields && max_partitions > partition_count) {
            fields[partition_count].str = field_start;
            fields[partition_count].len = field_end - field_start;
        }
        partition_count++;
        if (partition_count > max_partitions) {
            if (err) *err = PARTITION_OVERFLOW;
            return partition_count;
        }
        field_end++;
        field_start = field_end;
    }

    if (*(field_end-1) == '\0' && partition_count < max_partitions && fields) {
        *field_end = '\0';
        fields[partition_count].str = field_start;
        fields[partition_count].len = 0;
        partition_count++;
    } else if (*(field_end-1) == '\0' && partition_count <= max_partitions) {
        if (err) *err = PARTITION_OVERFLOW;
    }
    return partition_count;
}

int parse_double(char* field, double* target) {
    char* endptr = NULL;

    const int old_errno = errno;
    errno = 0;
    const double t = strtod(field, &endptr);

    if (endptr == field || *endptr != '\0') {
        errno = old_errno;
        return -1;
    }

    if (errno == ERANGE) {
        return -1;
    }

    *target = t;
    errno = old_errno;
    return 0;
}

int parse_stop_from_line(csv_line* line, struct sstop *sstop) {
    if (!line || !sstop || line->num_fields != 5) {
        return -1;
    }

    if (line->fields[0].len > 25 || line->fields[1].len > 50 || line->fields[4].len > 25) {
        return -1;
    }
    size_t i;
    for (i = 0; i < line->num_fields-1; i++) {
        if (line->fields[i].len == 0) {
            return -1;
        }
    }

    memset(sstop, 0, sizeof(*sstop));

    if (parse_double(line->fields[3].str, &sstop->latitude) == -1 ||
        parse_double(line->fields[2].str, &sstop->longitude) == -1) {
        return -1;
    }


    memcpy(sstop->id, line->fields[0].str, line->fields[0].len);
    memcpy(sstop->name, line->fields[1].str, line->fields[1].len);
    memcpy(sstop->parent_station, line->fields[4].str, line->fields[4].len);

    return 0;
}

char* walk_line_until_(const char* base, const char delimiter) {
    char* wanderer = (char*) base;

    while (*wanderer != '\n' && *wanderer != '\0') {
        if (*wanderer == delimiter) {
            return wanderer;
        }
        wanderer++;
    }

    return wanderer;
}
