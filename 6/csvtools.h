//
//  Copyright 2026 Andrin Azzola
//

#ifndef CSVTOOLS_H_
#define CSVTOOLS_H_

#include <stdio.h>
#include "types.h"


#define _Nullable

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

struct str {
    char *str;
    size_t len;
};

typedef struct str field_t;

struct str_buffer {
    struct str str;
    size_t buffer_size;
};

typedef struct {
    struct str_buffer buf;
    field_t *fields;
    size_t num_fields;
} csv_line;

typedef csv_line csv_header_t;

int init_csv_line(csv_line *line, size_t num_fields);

int csv_parse_header(FILE *file, csv_header_t *header);

int csv_iterate(FILE* csvf, csv_line *cline, size_t num_fields, int *err);

int parse_double(char* field, double* target);

int parse_stop_from_line(csv_line* line, struct sstop *sstop);

size_t partition_csv_line(char* line, char delimiter, int _Nullable *err,
    field_t* _Nullable fields, size_t max_partitions);

#endif  // CSVTOOLS_H_

