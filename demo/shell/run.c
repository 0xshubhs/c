#include <stdio.h>
#include <stdlib.h>
#include <sys/wait.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "usage:   %s command [args...]\n", argv[0]);
        fprintf(stderr, "example: %s ls -l /tmp\n", argv[0]);
        return 1;
    }

    char **args = argv + 1;

    printf("[parent %d] my list starts at argv[1], so args[0] = \"%s\"\n", getpid(), args[0]);
    for (int i = 0; args[i] != NULL; i++)
        printf("           args[%d] = \"%s\"\n", i, args[i]);
    printf("\n");
    fflush(stdout);

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        execvp(args[0], args);
        perror("execvp");
        exit(EXIT_FAILURE);
    }

    int status;
    waitpid(pid, &status, 0);

    printf("\n[parent] child %d is done. ", (int)pid);
    if (WIFEXITED(status))
        printf("It exited normally with code %d.\n", WEXITSTATUS(status));
    else if (WIFSIGNALED(status))
        printf("It was killed by signal %d.\n", WTERMSIG(status));
    printf("[parent] a shell would now print its prompt again.\n");
    return 0;
}
