//
//  Copyright 2026 Andrin Azzola
//

#define _GNU_SOURCE

#include "csvtools.h"
#include <string.h>
#include <errno.h>
#include <stdlib.h>
#include <stdint.h>



#define PAGE_SIZE 4096
#define _Nullable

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

int init_csv_line(csv_line *line, const size_t num_fields) {
    if (!line) {
        return -1;
    }

    line->num_fields = 0;
    line->buf.str.len = 0;
    line->buf.buffer_size = 0;
    line->buf.str.str = NULL;

    if ((line->fields = (field_t*) malloc(sizeof(field_t) * num_fields)) == NULL) {
        return -1;
    }

    return 0;
}

int csv_iterate(FILE* csvf, csv_line *cline, size_t num_fields, int *err) {
    if (!csvf) {
        if (err) *err = -1;
        return 0;
    }

    if (!cline) {
        if (err) *err = -1;
        return 0;
    }

    ssize_t line_len = getline(&cline->buf.str.str, \
        &cline->buf.buffer_size, csvf);

    if (line_len == (ssize_t) -1) {
        if (err) *err = 1;
        return 0;
    }

    cline->buf.str.len = line_len;

    size_t partitions = partition_csv_line(cline->buf.str.str, ',', err, cline->fields, num_fields);

    cline->num_fields = partitions;

    return 1;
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

size_t partition_csv_line(char* line, const char delimiter, \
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

    while (*field_end != '\0') {  // second case for compatibility reasons with C strings
        field_end = walk_line_until_(field_end, delimiter);
        *field_end = '\0';
        if (fields && max_partitions > partition_count) {
            fields[partition_count].str = field_start;
            fields[partition_count].len = field_end - field_start;
        }

        ++partition_count;

        if (partition_count > max_partitions) {
            if (err) *err = PARTITION_OVERFLOW;
            return partition_count;
        }
        field_end++;
        field_start = field_end;
    }

    return partition_count;
}

