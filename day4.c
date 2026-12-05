#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 4100
#define MAX_LEN 500

int64_t ex1(FILE *fptr)
{
    char lines[MAX_LINES][MAX_LEN];
    int count = 0;

    while (count < MAX_LINES && fgets(lines[count], MAX_LEN, fptr) != NULL)
    {
        // Optional: remove trailing newline
        lines[count][strcspn(lines[count], "\n")] = '\0';
        count++;
    }
    int usable_i = count;
    int len;
    int total = 0;
    for (int i = 0; i < usable_i; i++)
    {
        len = strlen(lines[i]);
        for (int p = 1; p <= len; p++)
        {
            bool ok = true;
            for (int slot = 0; slot < p && ok; slot++)
            {
                char expected = '?';
                for (int pos = slot; pos < len; pos += p)
                {
                    if (lines[i][pos] == '?')
                    {
                        continue;
                    }
                    if (expected == '?')
                    {
                        expected = lines[i][pos];
                    }
                    else if (lines[i][pos] != expected)
                    {
                        ok = false;
                        break;
                    }
                }
            }
            if (ok)
            {
                total += p;
                break;
            }
        }
    }

    return total;
}

int64_t ex2(FILE *fptr)
{
    // Part 2 logic...
    char line[MAX_LINES * MAX_LEN];
    int count = 0;
    char l[MAX_LEN];
    int len = 0;

    while (count < MAX_LINES && fgets(l, MAX_LEN, fptr) != NULL)
    {
        l[strcspn(l, "\r\n")] = '\0';
        strcat(line, l);
        count++;
        len += strlen(l);
    }
    int total = 0;
    for (int p = 1; p <= len; p++)
    {
        bool ok = true;
        for (int slot = 0; slot < p && ok; slot++)
        {
            char expected = '?';
            for (int pos = slot; pos < len; pos += p)
            {
                if (line[pos] == '?')
                {
                    continue;
                }
                if (expected == '?')
                {
                    expected = line[pos];
                }
                else if (line[pos] != expected)
                {
                    ok = false;
                    break;
                }
            }
        }
        if (ok)
        {
            total += p;
            break;
        }
    }

    return total;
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

    printf("Ex1: %lld\n", (long long)ex1(fptr));
    rewind(fptr); // Reset file cursor back to byte 0 for Part 2
    printf("Ex2: %lld\n", (long long)ex2(fptr));

    fclose(fptr);
    return 0;
}