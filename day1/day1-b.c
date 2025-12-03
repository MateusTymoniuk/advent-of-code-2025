#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct DialNumber {
    int number;
    struct DialNumber* before;
    struct DialNumber* after;
} DialNumber;

int main() {
    DialNumber dial[100];

    for (int i = 0; i < 100; i++) {
        if (i == 0) {
            dial[i].number = i;
        } else if (i == 99) {
            dial[i].number = i;
        } else {
            dial[i].number = i;
            dial[i].before = &dial[i-1];
            dial[i].after = &dial[i+1];
        }
    }

    dial[0].before = &dial[99];
    dial[0].after = &dial[1];

    dial[99].before = &dial[98];
    dial[99].after = &dial[0];

    FILE *fptr;
    fptr = fopen("day1.txt", "r");
    char line[10];

    int zeroCount = 0;

    DialNumber position = dial[50];

    while(fgets(line, 10, fptr)) {
        // this needs to be of size 2
        // position 0 will be a copy from the line
        // and position one will be the '\0' char
        // this avoid garbage when doing the strncpy, as it doesn't copy
        // the ending char '\0'
        char movementString[2];
        strncpy(movementString, line, 1);
        char* sizePtr = strtok(line, movementString);
        int size = atoi(sizePtr);
        char movement = movementString[0];
        if ('L' == movement) {
            for (int i = size; i > 0; i--) {
                position = *dial[position.number].before;
                if (position.number == 0) {
                    zeroCount++;
                }
            }
        } else {
            for (int i = size; i > 0; i--) {
                position = *dial[position.number].after;
                if (position.number == 0) {
                    zeroCount++;
                }
            }
        }
    }

    fclose(fptr);

    printf("%d\n", zeroCount);

    return 0;
}
