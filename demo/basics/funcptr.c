#include <stdio.h>
#include <string.h>

int say_hi(char **args)
{
    if (args[1] != NULL)
        printf("  hi, %s!\n", args[1]);
    else
        printf("  hi, stranger!\n");
    return 1;
}

int say_bye(char **args)
{
    (void)args;
    printf("  bye\n");
    return 0;
}

char *names[] = {"hi", "bye"};
int (*actions[])(char **) = {say_hi, say_bye};

int main(void)
{
    char *line1[] = {"hi", "world", NULL};
    char *line2[] = {"bye", NULL};
    char **typed[] = {line1, line2};
    int how_many = sizeof names / sizeof names[0];

    printf("a function also lives at an address:\n");
    printf("  say_hi is at %p, and actions[0] holds %p\n\n", (void *)say_hi, (void *)actions[0]);

    for (int t = 0; t < 2; t++) {
        char **args = typed[t];
        printf("user typed \"%s\":\n", args[0]);
        for (int i = 0; i < how_many; i++) {
            if (strcmp(args[0], names[i]) == 0) {
                int result = actions[i](args);
                printf("  names[%d] matched, actions[%d](args) returned %d\n\n", i, i, result);
            }
        }
    }

    printf("this is how a shell finds builtins like cd and exit: a table, not an if/else chain\n");
    return 0;
}
