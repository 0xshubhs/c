#include <stdio.h>
#include <string.h>

int main(int argc, char **argv)
{
    char *filename = "out/saved.txt";
    if (argc > 1)
        filename = argv[1];

    char *rows[] = {"first line", "second line", "the end", NULL};

    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        perror(filename);
        return 1;
    }

    int lines = 0;
    long bytes = 0;
    for (int i = 0; rows[i] != NULL; i++) {
        fprintf(fp, "%s\n", rows[i]);
        bytes += strlen(rows[i]) + 1;
        lines++;
    }

    if (fclose(fp) != 0) {
        perror("fclose");
        return 1;
    }

    printf("wrote %d lines (%ld bytes, counting each '\\n') to %s\n", lines, bytes, filename);
    printf("look at it with:  cat %s\n\n", filename);
    printf("\"w\" mode empties the file first, so old text never stays behind at the end.\n");
    printf("fclose matters: the bytes may sit in a buffer until the file is closed.\n");
    return 0;
}
