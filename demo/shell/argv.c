#include <stdio.h>

int main(int argc, char **argv)
{
    printf("argc = %d   (how many words)\n", argc);
    for (int i = 0; argv[i] != NULL; i++)
        printf("argv[%d] = \"%s\"\n", i, argv[i]);
    printf("argv[%d] = NULL\n\n", argc);

    printf("char **argv has the same shape as the args from your shsh_parseline.\n");
    printf("When your shell runs a program, this list is exactly what that program receives.\n");
    return 0;
}
