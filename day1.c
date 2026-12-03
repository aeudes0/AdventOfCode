#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>

#define MAX_VAL 10000
#define TOP_VALUE 3

typedef struct
{
    int32_t counter;
    int32_t value;
} Entry;

int32_t ex1(void)
{
    FILE *fptr = fopen("day1_example.txt", "r");
    if (fptr == NULL)
    {
        perror("Failed to open input.txt");
        return -1;
    }
    Entry tab[MAX_VAL];
    int entry_count = 0;

    int current;
    while (fscanf(fptr, "%d", &current) == 1)
    {
        bool found = false;
        for (int i = 0; i < entry_count; i++)
        {
            if (tab[i].value == current)
            {
                tab[i].counter++;
                found = true;
                break;
            }
        }
        if (!found && entry_count < MAX_VAL)
        {
            tab[entry_count].counter = 1;
            tab[entry_count].value = current;
            entry_count++;
        }
    }
    fclose(fptr);

    Entry top[TOP_VALUE] = {0};
    for (int j = 0; j < entry_count; j++)
    {
        if (tab[j].counter > top[TOP_VALUE - 1].counter)
        {
            int k = TOP_VALUE - 1;
            while (k > 0 && tab[j].counter > top[k - 1].counter)
            {
                top[k] = top[k - 1];
                k--;
            }
            top[k] = tab[j];
        }
    }
    printf("1: %d 2: %d 3: %d \n", top[0].value, top[1].value, top[2].value);
    return top[0].value * top[1].value * top[2].value;
}

int32_t ex2(void)
{
    FILE *fptr = fopen("input.txt", "r");
    if (fptr == NULL)
    {
        perror("Failed to open input.txt");
        return -1;
    }
    Entry tab[MAX_VAL];
    int entry_count = 0;

    int current;
    while (fscanf(fptr, "%d", &current) == 1)
    {
        bool found = false;
        for (int i = 0; i < entry_count; i++)
        {
            if (tab[i].value == current)
            {
                tab[i].counter++;
                found = true;
                break;
            }
        }
        if (!found && entry_count < MAX_VAL)
        {
            tab[entry_count].counter = 1;
            tab[entry_count].value = current;
            entry_count++;
        }
    }
    fclose(fptr);

    Entry bottom[TOP_VALUE];
    for (int i = 0; i < TOP_VALUE; i++)
    {
        bottom[i].counter = INT32_MAX;
        bottom[i].value = 0;
    }

    for (int j = 0; j < entry_count; j++)
    {
        if (tab[j].counter < bottom[TOP_VALUE - 1].counter)
        {
            int k = TOP_VALUE - 1;
            while (k > 0 && tab[j].counter < bottom[k - 1].counter)
            {
                bottom[k] = bottom[k - 1];
                k--;
            }
            bottom[k] = tab[j];
        }
    }

    printf("Least 1: %d 2: %d 3: %d \n", bottom[0].value, bottom[1].value, bottom[2].value);
    return bottom[0].value * bottom[1].value * bottom[2].value;
    return 0;
}

int main(void)
{
    printf("Ex1: %d\n", ex1());
    printf("Ex2: %d\n", ex2());
    return 0;
}