#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 256

int64_t ex1(FILE *fptr)
{
    // Part 1 logic...
    char const waypoint[] = "roygbvroygbv";
    int const len = sizeof(waypoint);
    int steps = 0;
    int current = 0;
    int cmd;
    while ((cmd = getc(fptr)) != EOF)
    {
        for (int i = current + 1; i < len; i++)
        {
            if (waypoint[i] == cmd)
            {

                steps = steps + i - current;
                current = i;
                if (current >= 6)
                {
                    current = current - 6;
                }
                break;
            }
        }
    }
    return steps;
}
typedef struct
{
    int letter;
    int count;
} Entry;

int64_t ex2(FILE *fptr)
{
    // Part 2 logic...

    Entry tab_entry[6] = {
        {'r', 0}, {'o', 0}, {'y', 0}, {'g', 0}, {'b', 0}, {'v', 0}};
    int nbentry = (int)sizeof(tab_entry) / sizeof(tab_entry[0]);
    int steps = 0;
    int current = 0;
    int cmd;
    while ((cmd = getc(fptr)) != EOF)
    {
        for (int i = 0; i < nbentry; i++)
        {
            if (cmd == tab_entry[i].letter)
            {
                tab_entry[i].count++;
            }
        }
    }

    bool remaining = true;
    while (remaining)
    {
        remaining = false;
        for (int step = 6; step >= 1; step--)
        {
            int i = (current + step) % 6;
            if (tab_entry[i].count != 0)
            {
                int dist = (i - current + 6) % 6;
                if (dist == 0)
                {
                    dist = 6;
                }
                steps = steps + dist;
                tab_entry[i].count--;
                current = i;

                while (tab_entry[i].count > 0)
                {
                    steps += 6;
                    tab_entry[i].count--;
                }

                remaining = true;
                break; // Restart search from the new 'current' position
            }
        }
    }
    return steps;
}

int main(void)
{
    const char *input_file = "input.txt";

    FILE *fptr = fopen(input_file, "r");
    if (fptr == NULL)
    {
        perror(input_file);
        return 1;
    }

    printf("Ex1: %lld \n", ex1(fptr));
    rewind(fptr); // Reset file cursor back to byte 0 for Part 2
    printf("Ex2: %lld\n", ex2(fptr));

    fclose(fptr);
    return 0;
}