#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 2560
#define MAX_LEN 256
int usable_i;
int usable_j;

int64_t ex1(FILE *fptr)
{
    // Part 1 logic...
    char lines[MAX_LINES][MAX_LEN];
    int count = 0;

    while (count < MAX_LINES && fgets(lines[count], MAX_LEN, fptr) != NULL)
    {
        // Optional: remove trailing newline
        lines[count][strcspn(lines[count], "\n")] = '\0';
        count++;
    }
    usable_i = count;
    usable_j = strlen(lines[0]);
    // int y1 = 0;
    // int y2 = 0;
    int trees = 0;
    // Print stored lines
    for (int i = 0; i < usable_i; i++)
    {
        for (int x1 = 0; x1 < usable_j; x1++)
        {
            if (lines[i][x1] == '#')
            {
                for (int x2 = x1 + 1; x2 < usable_j; x2++)
                {
                    if (lines[i][x2] == '#')
                    {
                        if ((i + (x2 - x1)) < usable_i && (i + (x2 - x1)) > 0)
                        {
                            if ((lines[i + (x2 - x1)][x1] == '#') && (lines[i + (x2 - x1)][x2] == '#'))
                            {
                                trees++;
                            }
                        }
                    }
                }
            }
        }
    }
    return trees;
}

int64_t ex2(FILE *fptr)
{
    typedef struct
    {
        int x_tree;
        int y_tree;
    } Coord;
    // Part 1 logic...
    char lines[MAX_LINES][MAX_LEN];
    int count = 0;

    while (count < MAX_LINES && fgets(lines[count], MAX_LEN, fptr) != NULL)
    {
        // Optional: remove trailing newline
        lines[count][strcspn(lines[count], "\n")] = '\0';
        count++;
    }
    usable_i = count;
    usable_j = strlen(lines[0]);
    int MAX_TREE = usable_i * usable_j;
    Coord tab[MAX_TREE];

    int trees = 0;
    int nbh = 0;
    for (int i = 0; i < usable_i; i++)
    {
        for (int j = 0; j < usable_j; j++)
        {
            if (lines[i][j] == '#')
            {
                tab[nbh].x_tree = i;
                tab[nbh].y_tree = j;
                nbh++;
            }
        }
    }

    for (int i = 0; i < nbh; i++)
    {
        for (int j = 0; j < nbh; j++)
        {
            if (i == j)
            {
                continue;
            }

            int dx = tab[i].x_tree - tab[j].x_tree;
            int dy = tab[i].y_tree - tab[j].y_tree;

            int cx = tab[i].x_tree - dy;
            int cy = tab[i].y_tree + dx;
            int dx2 = tab[j].x_tree - dy;
            int dy2 = tab[j].y_tree + dx;

            if (cx < 0 || cx >= usable_i || cy < 0 || cy >= usable_j ||
                dx2 < 0 || dx2 >= usable_i || dy2 < 0 || dy2 >= usable_j)
            {
                continue;
            }

            if (lines[cx][cy] == '#' && lines[dx2][dy2] == '#')
            {
                trees++;
            }
        }
    }
    return trees / 4;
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