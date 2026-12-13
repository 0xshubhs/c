#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct row {
    char *text;
    size_t len;
};

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "usage:   %s file\n", argv[0]);
        fprintf(stderr, "example: %s editor/readfile.c\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror(argv[1]);
        return 1;
    }

    struct row *rows = NULL;
    int numrows = 0;
    char *line = NULL;
    size_t line_cap = 0;
    ssize_t len;

    while ((len = getline(&line, &line_cap, fp)) != -1) {
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r'))
            len--;

        struct row *bigger = realloc(rows, (numrows + 1) * sizeof(struct row));
        if (bigger == NULL) {
            fprintf(stderr, "out of memory\n");
            return 1;
        }
        rows = bigger;

        rows[numrows].text = malloc(len + 1);
        if (rows[numrows].text == NULL) {
            fprintf(stderr, "out of memory\n");
            return 1;
        }
        memcpy(rows[numrows].text, line, len);
        rows[numrows].text[len] = '\0';
        rows[numrows].len = len;
        numrows++;
    }
    free(line);
    fclose(fp);

    printf("loaded %d lines from %s into an array of struct row\n\n", numrows, argv[1]);
    for (int i = 0; i < numrows; i++)
        printf("%4d | %s\n", i + 1, rows[i].text);
    printf("\nrows[%d].len = %zu. Each line is its own malloc'd string, so the editor can grow\n",
           0, numrows > 0 ? rows[0].len : 0);
    printf("or shrink one line when you type, without touching the others.\n");

    for (int i = 0; i < numrows; i++)
        free(rows[i].text);
    free(rows);
    return 0;
}
