//
// Copyright Andrin Azzola, 2025
//

#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>


#define EXT_ASCII_SIZE 256
#define nullptr NULL


typedef size_t BadCharacterShift;

typedef struct {
    char *needle;

    union {
        char *fpath;
        FILE *fp;
    } file;

    int opened;
} state;

typedef struct {
    char *sstring;
    size_t length;
} str;

typedef struct {
    str needle;
    size_t *T;
} sstr;


int chckargs(const int argc, char **argv, state *args) {
    if (argc != 3) {
        return 0;
    }

    args->needle = argv[1];
    args->file.fpath = argv[2];
    args->opened = 0;
    return 1;
}

int chckfile(state *s) {
    FILE *fp;
    if ((fp = fopen(s->file.fpath, "r")) == NULL) {
        return 0;
    }
    s->file.fp = fp;
    s->opened = 1;
    return 1;
}

int chck_occurrences(const str *line, const sstr *needle);

void process_file(const state *args, const sstr *needle);

char *bmh_search(const str *haystack, const sstr *needle);

void preprocess_pattern(const str *pattern, BadCharacterShift *table, size_t alphabet_size);


int main(const int argc, char *argv[]) {
    BadCharacterShift bchtbl[EXT_ASCII_SIZE];

    state args;
    if (!chckargs(argc, argv, &args)) {
        exit(1);
    }

    /*file to search through*/
    if (!chckfile(&args)) {
        printf("[!] Error");
        exit(1);
    }


    const str needle = {args.needle, strlen(args.needle)};
    const sstr pattern = {needle, bchtbl};

    preprocess_pattern(&needle, bchtbl, EXT_ASCII_SIZE);
    process_file(&args, &pattern);

    fclose(args.file.fp);

    return 0;
}

void compute_bad_character_table(const str *pattern, BadCharacterShift *table, size_t alphabet_size) {
    const size_t p_len = pattern->length;

    for (size_t i = 0; i < alphabet_size; i++) {
        table[i] = p_len;
    }

    for (size_t i = 0; i < p_len - 1; i++) {
        table[(size_t) pattern->sstring[i]] = p_len - 1 - i;
    }
}

void preprocess_pattern(const str *pattern, BadCharacterShift *const table, const size_t alphabet_size) {
    compute_bad_character_table(pattern, table, alphabet_size);
}

char *bmh_search(const str *haystack, const sstr *needle) {
    // bad character rule
    if (haystack->length < needle->needle.length) {
        return nullptr;
    }
    size_t k = 0;
    size_t i = needle->needle.length - 1;

    while (i <= haystack->length) {
        while (haystack->sstring[i - k] == needle->needle.sstring[needle->needle.length - k - 1]) {
            if (k == needle->needle.length - 1) {
                return &haystack->sstring[i - needle->needle.length + 1];
            }
            k++;
        }

        i += needle->T[(int) haystack->sstring[i - k]];
        k = 0;
    }
    return nullptr;
}

int chck_occurrences(const str *line, const sstr *needle) {
    return bmh_search(line, needle) ? 1 : 0;
}

void process_line(const str *line, const sstr *needle) {
    if (chck_occurrences(line, needle)) {
        write(STDOUT_FILENO, line->sstring, line->length);
    }
}

void handle_last_line(char *line, const sstr *needle) {
    if (*line) {
        const size_t line_length = strlen(line);
        const str haystack = {line, line_length};
        process_line(&haystack, needle);
    }
}

void process_file(const state *args, const sstr *needle) {
    char *lineptr = nullptr;

    size_t buf_size = 0;

    str line;

    // fgets
    ssize_t line_length;
    while ((line_length = getline(&lineptr, &buf_size, args->file.fp)) != -1) {
        line.sstring = lineptr;
        line.length = line_length;
        process_line(&line, needle);
    }

    free(lineptr);
}
