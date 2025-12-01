#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int GetFileLineCount(const char* path) {
    FILE* fp = fopen(path, "r");
    int lines;
    if (fp == NULL) {
        printf("Couldn't open file %s\n", path);
        exit(-1);
    }

    while (!feof(fp)) {
        char ch = fgetc(fp);
        if (ch == '\n') {
            lines++;
        }
    }

    fclose(fp);
    return lines;
}

void FetchInput(int* dest, const int line_count, const char* path) {
    FILE* fp = fopen(path, "r");

    for (int i=0; i<line_count; i++) {
        char dir = 0;
        int dist = 0;
        fscanf(fp, "%c%d\n", &dir, &dist);

        if (dir == 'L') dist *= -1;
        dest[i] = dist;
    }

    fclose(fp);
}

static inline int UpdateDial(const int dial, const int rotation, int* times_with_zero) {
    // We're just brute forcing it ¯\_(ツ)_/¯
    int dir = (rotation >= 0) ? 1 : -1;
    int new_dial = dial;
    for (int i=0; i<abs(rotation); i++) {
        new_dial += dir;
        if (new_dial > 99) new_dial = 0;
        else if (new_dial < 0) new_dial = 99;

        if (new_dial == 0) (*times_with_zero)++;
    }

    return new_dial;
}

int main() {
    char* file_path = "input.txt";
    int line_count = GetFileLineCount(file_path);
    int inputs[sizeof(int)*line_count];
    FetchInput(inputs, line_count, file_path);

    int dial = 50;
    int times_with_zero = 0;
    for (int i=0; i<line_count; i++) {
        dial = UpdateDial(dial, inputs[i], &times_with_zero);
    }

    printf("Answer: %d\n", times_with_zero);
    return 0;
}
