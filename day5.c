#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LINE_LEN 1024
#define MAX_OPS 64
#define MAX_OP_LEN 32
#define MAX_RESULTS 100000
#define MAX_INT 1024
//[9] [*9] [/2] [1->9] [oct] [bksp]

int bksp(int in)
{
    char val[MAX_INT];
    char val_reduced[MAX_INT - 1];

    sprintf(val, "%d", in);
    int reduced = 0;
    int len = strlen(val);
    if (len > 1)
    {
        for (int i = 0; i < len - 1; i++)
        {
            val_reduced[i] = val[i];
        }
        reduced = atoi(val_reduced);
    }

    return reduced;
}

int64_t apply_oct(int64_t val)
{
    if (val == 0)
    {
        return 0;
    }
    char buf[64];
    snprintf(buf, sizeof(buf), "%llo", (unsigned long long)val);
    return atoll(buf);
}

int64_t apply_replace(int64_t val, const char *op)
{
    // Format attendu : "A->B" (A et B peuvent avoir plusieurs chiffres)
    const char *arrow = strstr(op, "->");
    char from[32] = {0};
    char to[32] = {0};

    size_t from_len = (size_t)(arrow - op);
    strncpy(from, op, from_len);
    strcpy(to, arrow + 2);

    char src[64];
    char dst[128] = {0};
    snprintf(src, sizeof(src), "%lld", (long long)val);

    char *p = src;
    while (*p != '\0')
    {
        if (strncmp(p, from, from_len) == 0)
        {
            strcat(dst, to);
            p += from_len;
        }
        else
        {
            size_t cur = strlen(dst);
            dst[cur] = *p;
            dst[cur + 1] = '\0';
            p++;
        }
    }
    return atoll(dst);
}

int64_t apply_op(int64_t val, const char *op)
{
    if (strcmp(op, "noop") == 0)
    {
        return val;
    }
    if (strcmp(op, "bksp") == 0)
    {
        return val / 10;
    }
    if (strcmp(op, "oct") == 0)
    {
        return apply_oct(val);
    }
    if (op[0] == '*')
    {
        return val * atoll(op + 1);
    }
    if (op[0] == '/')
    {
        int64_t div = atoll(op + 1);
        return (div != 0) ? (val / div) : 0;
    }
    if (strstr(op, "->") != NULL)
    {
        return apply_replace(val, op);
    }

    // Cas [A] : concatène A à droite (ou remplace 0 par A)
    if (val == 0)
    {
        return atoll(op);
    }
    char buf[64];
    snprintf(buf, sizeof(buf), "%lld%s", (long long)val, op);
    return atoll(buf);
}

void add_unique(int64_t *arr, int *count, int64_t val)
{
    for (int i = 0; i < *count; i++)
    {
        if (arr[i] == val)
        {
            return;
        }
    }
    arr[(*count)++] = val;
}

int64_t ex1(FILE *fptr)
{
    char line[MAX_LINE_LEN];
    if (fgets(line, sizeof(line), fptr) == NULL)
    {
        return 0;
    }

    char ops[MAX_OPS][MAX_OP_LEN];
    int count = 0;

    // Bouton fictif "noop" pour couvrir 0, 1, 2 et 3 appuis avec 3 boucles
    strcpy(ops[count++], "noop");

    char *tok = strtok(line, " \r\n");
    while (tok != NULL && count < MAX_OPS)
    {
        size_t tlen = strlen(tok);
        if (tlen >= 2 && tok[0] == '[' && tok[tlen - 1] == ']')
        {
            tok[tlen - 1] = '\0';
            strncpy(ops[count], tok + 1, MAX_OP_LEN - 1);
            ops[count][MAX_OP_LEN - 1] = '\0';
            count++;
        }
        tok = strtok(NULL, " \r\n");
    }

    static int64_t possible[MAX_RESULTS];
    int nb_possible = 0;

    for (int i = 0; i < count; i++)
    {
        int64_t v1 = apply_op(0, ops[i]);
        for (int j = 0; j < count; j++)
        {
            int64_t v2 = apply_op(v1, ops[j]);
            for (int k = 0; k < count; k++)
            {
                int64_t v3 = apply_op(v2, ops[k]);
                add_unique(possible, &nb_possible, v3);
            }
        }
    }

    int64_t sum = 0;
    for (int i = 0; i < nb_possible; i++)
    {
        sum += possible[i];
    }
    return sum;
}
#define MAX_DISPLAY 9999
int64_t ex2(FILE *fptr)
{

    char line[MAX_LINE_LEN];
    if (fgets(line, sizeof(line), fptr) == NULL)
    {
        return 0;
    }

    char ops[MAX_OPS][MAX_OP_LEN];
    int count = 0;

    char *tok = strtok(line, " \r\n");
    while (tok != NULL && count < MAX_OPS)
    {
        size_t tlen = strlen(tok);
        if (tlen >= 2 && tok[0] == '[' && tok[tlen - 1] == ']')
        {
            tok[tlen - 1] = '\0';
            strncpy(ops[count], tok + 1, MAX_OP_LEN - 1);
            ops[count][MAX_OP_LEN - 1] = '\0';
            count++;
        }
        tok = strtok(NULL, " \r\n");
    }

    // File d'attente (queue) et tableau des états déjà vus
    int64_t queue[MAX_DISPLAY + 1];
    bool visited[MAX_DISPLAY + 1] = {false};

    int head = 0;
    int tail = 0;

    // État initial : 0
    queue[tail++] = 0;
    visited[0] = true;

    while (head < tail)
    {
        int64_t cur = queue[head++];

        for (int i = 0; i < count; i++)
        {
            int64_t next = apply_op(cur, ops[i]);

            // Si le résultat dépasse 4 chiffres (> 9999), le bouton n'a aucun effet
            if (next < 0 || next > MAX_DISPLAY)
            {
                continue;
            }

            if (!visited[next])
            {
                visited[next] = true;
                queue[tail++] = next;
            }
        }
    }

    int64_t sum = 0;
    for (int i = 0; i < tail; i++)
    {
        sum += queue[i];
    }
    return sum;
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

    printf("\n Ex1: %lld\n", (long long)ex1(fptr));
    rewind(fptr); // Reset file cursor back to byte 0 for Part 2
    printf("Ex2: %lld\n", (long long)ex2(fptr));

    fclose(fptr);
    return 0;
}