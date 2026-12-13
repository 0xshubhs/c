#include <stdio.h>

int main(void)
{
    char *args[] = {"ls", "-l", "/tmp", NULL};
    char **p = args;

    printf("args is a list of addresses. Each one points at a word somewhere else:\n");
    for (int i = 0; args[i] != NULL; i++)
        printf("  args[%d] = %p  ->  \"%s\"\n", i, (void *)args[i], args[i]);
    printf("  args[3] = NULL            <- the end marker, so loops know where to stop\n\n");

    printf("char **p = args;   p points at the start of the list\n\n");
    printf("  you write    you get              example\n");
    printf("  p            the whole list       pass it on: execvp(p[0], p)\n");
    printf("  *p           the first word       \"%s\"\n", *p);
    printf("  **p          its first letter     '%c'\n", **p);
    printf("  p[1]         the second word      \"%s\"\n", p[1]);
    printf("  p[1][1]      2nd letter of 2nd    '%c'\n\n", p[1][1]);

    printf("each * goes one level down:  list -> word -> letter\n");
    printf("so  args = *shsh_parseline(line);  keeps only the first word.\n");
    return 0;
}
