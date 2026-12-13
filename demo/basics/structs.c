#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct line {
    int length;
    char *text;
};

void print_line(struct line *l)
{
    printf("  length %2d: \"%s\"\n", l->length, l->text);
}

int main(void)
{
    struct line first;
    first.text = "hello";
    first.length = strlen(first.text);
    printf("a struct groups values under one name\n");
    printf("  a struct variable uses a dot:       first.length = %d\n", first.length);

    struct line *p = &first;
    printf("  a pointer to a struct uses arrow:   p->length    = %d   (same as (*p).length)\n\n", p->length);

    char *words[] = {"one", "three", "seventeen"};
    int count = 3;
    struct line *lines = malloc(count * sizeof(struct line));
    if (lines == NULL)
        return 1;

    for (int i = 0; i < count; i++) {
        lines[i].text = words[i];
        lines[i].length = strlen(words[i]);
    }

    printf("an array of structs, the way an editor keeps the lines of a file:\n");
    for (int i = 0; i < count; i++)
        print_line(&lines[i]);

    free(lines);
    return 0;
}
