#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

struct id_range { unsigned int start, end; };

struct id_range_list {
    struct id_range* ranges;
    size_t length;
    size_t capacity;
};

static inline struct id_range_list NewIdRangeList(size_t start_cap) {
    struct id_range_list ids = { 0 };
    ids.capacity = start_cap;

    ids.ranges = calloc(start_cap, sizeof(struct id_range));
    if (ids.ranges == NULL) {
        printf("Failed to allocate memory for id ranges\n");
        exit(-1);
    }

    return ids;
}

static inline void IdRangeListAppend(struct id_range range, struct id_range_list* ids) {
    ids->ranges[ids->length] = range;
    ids->length++;

    if (ids->length >= ids->capacity) {
        ids->capacity *= 2;
        struct id_range* new_ptr = realloc(ids->ranges, sizeof(struct id_range)*ids->capacity);
        
        if (new_ptr == NULL) {
            printf("An error occured while reallocating memory for the id range list\n");
            exit(-1);
        }
        ids->ranges = new_ptr;
    }
}

struct id_range_list FetchRangesFromFile(char* path) {
    FILE* fp = fopen(path, "r");
    if (fp == NULL) {
        printf("Failed to open file %s\n", path);
        exit(-1);
    }

    struct id_range_list ids = NewIdRangeList(32);
    unsigned int start = 0;
    unsigned int end = 0;
    while (fscanf(fp, "%u-%u,", &start, &end) == 2) {
        IdRangeListAppend((struct id_range){start, end}, &ids);
    }

    fclose(fp);

    return ids;
}

static inline bool IdIsValid(char* id) {
    size_t id_length = strlen(id);
    if (id_length % 2 != 0) {
        // Invalid ids cannot have an odd number in length
        return true;
    }

    size_t id_length_half = id_length/2;

    for (int i=0; i<id_length_half; i++) {
        if (id[i] != id[i+id_length_half]) return true;
    }
    return false;
}

int main() {
    char* file = "practiceinput.txt";
    struct id_range_list ids = FetchRangesFromFile(file);

    unsigned int invalid_id_sum = 0;
    for (int i=0; i<ids.length; i++) {
        struct id_range range = ids.ranges[i];

        // I love brute forcing advent of code
        // Edge case for ranges of size 0
        if (range.end - range.start == 0) {
            char digits[20] = { 0 };
            sprintf(digits, "%u", range.start);
            if (!IdIsValid(digits)) {
                invalid_id_sum += range.start;
            } 
            continue;
        }
        for (unsigned int j=range.start; j<=range.end; j++) {
            char digits[20] = { 0 };
            sprintf(digits, "%u", j);
            if (!IdIsValid(digits)) {
                invalid_id_sum += j;
            }
        }
    }

    free(ids.ranges);
    ids.ranges = NULL;

    printf("%u\n", invalid_id_sum);
    return 0;
}