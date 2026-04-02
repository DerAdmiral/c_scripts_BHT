//
// Copyright (c) 2025 Andrin Azzola. All rights reserved
//

#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <limits.h>
#include <string.h>

#define MIN_ARGC 3

#define leftChild(i) (((i) << 1) + 1)
#define rightChild(i) (((i) << 1) + 2)
#define parent(i) (((i)-1) >> 1)

#define ROOT 0


#define nullptr NULL
int ints[256];

typedef struct  {
    int* start;
    size_t length;
} slice;

typedef struct {
    size_t nfloats;
    size_t requested_index;
} arginfo;

int check_argv(int argc, char** argv, arginfo *info);

void heapsort(const slice* array);

void heapify(const slice* array, int assume_sorted);

void swap(int* a, int* b);

int main(const int argc, char** argv) {
    arginfo info;
    if (!check_argv(argc, argv, &info)) {
        exit(1);
    }
    const slice array = {ints, info.nfloats};
    heapsort(&array);
    printf("%.2f", array.start[info.requested_index] / 100.0);
    exit(0);
}

int check_argv(const int argc, char** argv, arginfo *info) {
    if (argc < 3) {
        return 0;
    }
    char* success = nullptr;
    const int64_t lrequested_index = strtol(argv[1], &success, 10);
    if (!lrequested_index && success == argv[1]) {
        return 0;
    }

    if (sizeof(int) != sizeof(int64_t)) {
        if (lrequested_index > INT_MAX) {
            return 0;
        }
    }
    const int requested_index = (int) lrequested_index;

    if (requested_index < 0 || requested_index > 255) {
        return 0;
    }
    if (requested_index > argc - 2) {
        return 0;
    }

    int num_ints = 0;
    double converted = 0;
    for (int i = 2; i < argc; i++) {
        converted = strtod(argv[i], &success);
        if (!converted && success == argv[i]) {
            return 0;
        }
        ints[i - 2] = (int)(converted * 100);
        num_ints++;
    }

    if (requested_index >= num_ints) {
        return 0;
    }

    info->nfloats = num_ints;
    info->requested_index = requested_index;
    return 1;
}

void swap(int* a, int* b) {
    const int t = *a;
    *a = *b;
    *b = t;
}

void heapsort(const slice* array) {
    if (array->length == 1) {
        return;
    }
    heapify(array, 0);
    slice heap_partition;
    memcpy(&heap_partition, array, sizeof(slice));
    for (size_t i = array->length - 1; i > 0; i--) {
        swap(&array->start[0], &array->start[i]);
        heap_partition.length--;
        heapify(&heap_partition, 1);
    }
}

void repair_sorted_heap(const slice* array, size_t r) {
    size_t child = leftChild(r);
    size_t root = r;
    while (leftChild(root) < array->length) {
        if (array->start[child] < array->start[child + 1] && child+1 < array->length) {
            child++;
        }
        if (array->start[child] > array->start[r]) {
            swap(&array->start[child], &array->start[r]);
            root = child;
        } else {
            return;
        }
    }
}

void build_sorted_heap(const slice* array) {
    size_t start = parent(array->length-1) + 1;
    while (start) {
        start--;
        repair_sorted_heap(array, start);
    }
}


void heapify(const slice* array, int assume_sorted) {
    if (assume_sorted) {
        repair_sorted_heap(array, ROOT);
        return;
    }
    build_sorted_heap(array);
}
