#include <stdio.h>
#include <string.h>

void show_bytes(char *s, int n)
{
    for (int i = 0; i < n; i++) {
        if (s[i] == '\0')
            printf("[\\0]");
        else
            printf("[%c]", s[i]);
    }
    printf("\n");
}

int main(void)
{
    char line[] = "ls  -l /tmp";
    int n = sizeof line;
    char *words[8];
    int count = 0;

    printf("before strtok: ");
    show_bytes(line, n);
    printf("\n");

    char *token = strtok(line, " ");
    while (token != NULL) {
        words[count] = token;
        printf("strtok returned \"%s\", which starts at line[%td]\n", token, token - line);
        count++;
        token = strtok(NULL, " ");
    }
    words[count] = NULL;

    printf("\nafter strtok:  ");
    show_bytes(line, n);

    printf("\nThe space after each word became '\\0'. Nothing was copied:\n");
    printf("each words[i] points INTO line, so line must stay alive while you use words.\n");
    printf("That is why your shell frees args first and line second.\n\n");

    printf("words list: ");
    for (int i = 0; words[i] != NULL; i++)
        printf("\"%s\" ", words[i]);
    printf("NULL\n");
    return 0;
}
