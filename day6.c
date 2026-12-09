#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 2048
#define MAX_LEN 1000
#define MAX_NODES 4096
typedef struct
{
    int node;
    int count;
} Entry;

int64_t ex1(FILE *fptr)
{
    char l[MAX_LEN];
    static int nums[MAX_LINES][MAX_LEN];
    static int col_count[MAX_LINES];
    static Entry tab[MAX_NODES];
    int row = 0;
    int tab_size = 0;
    while (row < MAX_LINES && fgets(l, MAX_LEN, fptr) != NULL)
    {
        int col = 0;
        char *tok = strtok(l, "-,\r\n ");
        while (tok != NULL)
        {
            int val = atoi(tok);
            nums[row][col++] = val;

            bool found = false;
            for (int i = 0; i < tab_size; i++)
            {
                if (tab[i].node == val)
                {
                    found = true;
                    break;
                }
            }

            if (!found)
            {
                tab[tab_size].node = val;
                tab[tab_size].count = 0;
                tab_size++;
            }

            tok = strtok(NULL, "-,\r\n ");
        }
        col_count[row] = col;
        row++;
    }

    for (int i = 0; i < row; i++)
    {
        for (int k = 0; k < tab_size; k++)
        {
            if (tab[k].node == nums[i][0])
            {
                tab[k].count += col_count[i] - 1;
            }
        }
        for (int j = 1; j < col_count[i]; j++)
        {
            for (int k = 0; k < tab_size; k++)
            {
                if (tab[k].node == nums[i][j])
                {
                    tab[k].count++;
                }
            }
        }
    }
    int corner[4];
    int detected_corner = 0;
    for (int k = 0; k < tab_size; k++)
    {
        if (tab[k].count == 2)
        {
            corner[detected_corner] = tab[k].node;
            detected_corner++;
        }
    }
    static int all_dist[4][MAX_NODES];
    // int dist[MAX_NODES];
    int queue[MAX_NODES];
    int head = 0, tail = 0;

    for (int c = 0; c < 4; c++)
    {
        // 1. Mark every node as unvisited (-1) for corner c
        for (int i = 0; i < MAX_NODES; i++)
        {
            all_dist[c][i] = -1;
        }

        // 2. Reset queue and push corner[c] at distance 0
        head = 0;
        tail = 0;
        int start = corner[c];
        all_dist[c][start] = 0;
        queue[tail++] = start;

        // 3. Explore layer by layer
        while (head < tail)
        {
            int cur = queue[head++];

            // Find every neighbor of cur in nums
            for (int i = 0; i < row; i++)
            {
                if (nums[i][0] == cur)
                {
                    for (int j = 1; j < col_count[i]; j++)
                    {
                        int nb = nums[i][j];
                        if (all_dist[c][nb] == -1)
                        {
                            all_dist[c][nb] = all_dist[c][cur] + 1;
                            queue[tail++] = nb;
                        }
                    }
                }
                else
                {
                    for (int j = 1; j < col_count[i]; j++)
                    {
                        if (nums[i][j] == cur)
                        {
                            int nb = nums[i][0];
                            if (all_dist[c][nb] == -1)
                            {
                                all_dist[c][nb] = all_dist[c][cur] + 1;
                                queue[tail++] = nb;
                            }
                            break;
                        }
                    }
                }
            }
        }
    }

    // Find an adjacent corner to corner[0] (distance == 40 in a 41x41 grid)
    int b = 1;
    for (int c = 1; c < 4; c++)
    {
        if (all_dist[0][corner[c]] == 40)
        {
            b = c;
            break;
        }
    }

    // Local [0..40]x[0..40] coordinates of lights 1, 2, 3, and 2026
    int ids[4] = {1, 2, 3, 2026};
    int r[4], c[4];
    for (int i = 0; i < 4; i++)
    {
        int id = ids[i];
        r[i] = (all_dist[0][id] - all_dist[b][id] + 40) / 2;
        c[i] = (all_dist[0][id] + all_dist[b][id] - 40) / 2;
    }

    // Check all 8 orientations (4 rotations x 2 reflections)
    for (int mode = 0; mode < 8; mode++)
    {
        int rr[4], cc[4];
        for (int i = 0; i < 4; i++)
        {
            if (mode == 0)
            {
                rr[i] = r[i];
                cc[i] = c[i];
            }
            else if (mode == 1)
            {
                rr[i] = c[i];
                cc[i] = 40 - r[i];
            }
            else if (mode == 2)
            {
                rr[i] = 40 - r[i];
                cc[i] = 40 - c[i];
            }
            else if (mode == 3)
            {
                rr[i] = 40 - c[i];
                cc[i] = r[i];
            }
            else if (mode == 4)
            {
                rr[i] = r[i];
                cc[i] = 40 - c[i];
            }
            else if (mode == 5)
            {
                rr[i] = 40 - r[i];
                cc[i] = c[i];
            }
            else if (mode == 6)
            {
                rr[i] = c[i];
                cc[i] = r[i];
            }
            else
            {
                rr[i] = 40 - c[i];
                cc[i] = 40 - r[i];
            }
        }

        // Shift so light 1 lands at (47, 30)
        int dx = 47 - rr[0];
        int dy = 30 - cc[0];

        // Check if lights 2 and 3 land on (29, 59) and (56, 35)
        if (rr[1] + dx == 29 && cc[1] + dy == 59 &&
            rr[2] + dx == 56 && cc[2] + dy == 35)
        {
            printf("Coordinates of 2026: %d,%d\n", rr[3] + dx, cc[3] + dy);
        }
    }
    // 4. Find the unique light equidistant from all 4 corners
    for (int k = 0; k < tab_size; k++)
    {
        int id = tab[k].node;
        if (all_dist[0][id] != -1 &&
            all_dist[0][id] == all_dist[1][id] &&
            all_dist[1][id] == all_dist[2][id] &&
            all_dist[2][id] == all_dist[3][id])
        {
            return id;
        }
    }

    return 0;
}

int64_t ex2(FILE *fptr)
{
    char l[MAX_LEN];
    static int nums[MAX_LINES][MAX_LEN];
    static int col_count[MAX_LINES];
    int row = 0;

    while (row < MAX_LINES && fgets(l, MAX_LEN, fptr) != NULL)
    {
        int col = 0;
        char *tok = strtok(l, "-,\r\n ");
        while (tok != NULL)
        {
            nums[row][col++] = atoi(tok);
            tok = strtok(NULL, "-,\r\n ");
        }
        col_count[row] = col;
        row++;
    }

    int anchors[3] = {1, 2, 3};
    static int all_dist[3][MAX_NODES];
    int queue[MAX_NODES];
    int head = 0, tail = 0;

    for (int c = 0; c < 3; c++)
    {
        for (int i = 0; i < MAX_NODES; i++)
        {
            all_dist[c][i] = -1;
        }

        head = 0;
        tail = 0;
        int start = anchors[c];
        all_dist[c][start] = 0;
        queue[tail++] = start;

        while (head < tail)
        {
            int cur = queue[head++];

            for (int i = 0; i < row; i++)
            {
                if (nums[i][0] == cur)
                {
                    for (int j = 1; j < col_count[i]; j++)
                    {
                        int nb = nums[i][j];
                        if (all_dist[c][nb] == -1)
                        {
                            all_dist[c][nb] = all_dist[c][cur] + 1;
                            queue[tail++] = nb;
                        }
                    }
                }
                else
                {
                    for (int j = 1; j < col_count[i]; j++)
                    {
                        if (nums[i][j] == cur)
                        {
                            int nb = nums[i][0];
                            if (all_dist[c][nb] == -1)
                            {
                                all_dist[c][nb] = all_dist[c][cur] + 1;
                                queue[tail++] = nb;
                            }
                            break;
                        }
                    }
                }
            }
        }
    }

    int d1 = all_dist[0][2026];
    int d2 = all_dist[1][2026];
    int d3 = all_dist[2][2026];

    for (int x = 0; x <= 120; x++)
    {
        for (int y = 0; y <= 120; y++)
        {
            if (abs(x - 47) + abs(y - 30) == d1 &&
                abs(x - 29) + abs(y - 59) == d2 &&
                abs(x - 56) + abs(y - 35) == d3)
            {
                printf("Coordinates of 2026: %d,%d\n", x, y);
            }
        }
    }

    return 0;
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