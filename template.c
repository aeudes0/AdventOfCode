#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 256

int64_t ex1(FILE *fptr)
{
    // Part 1 logic...
    return 0;
}

int64_t ex2(FILE *fptr)
{
    // Part 2 logic...
    return 0;
}

int main(void)
{
    const char *input_file = "dayX_example.txt";

    FILE *fptr = fopen(input_file, "r");
    if (fptr == NULL)
    {
        perror(input_file);
        return 1;
    }

    printf("Ex1: %lld\n", (long long)ex1(fptr));
    rewind(fptr); // Reset file cursor back to byte 0 for Part 2
    printf("Ex2: %lld\n", (long long)ex2(fptr));

    fclose(fptr);
    return 0;
}