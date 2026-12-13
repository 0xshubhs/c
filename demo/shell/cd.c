#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

void print_cwd(char *who)
{
    char path[4096];

    if (getcwd(path, sizeof path) != NULL)
        printf("%-38s %s\n", who, path);
    else
        perror("getcwd");
}

int main(void)
{
    print_cwd("parent, at the start:");
    fflush(stdout);

    pid_t pid = fork();
    if (pid == 0) {
        if (chdir("/tmp") != 0)
            perror("chdir");
        print_cwd("  child, after chdir(\"/tmp\"):");
        return 0;
    }
    waitpid(pid, NULL, 0);

    print_cwd("parent, after the child's cd:");
    printf("  -> unchanged. The child moved, then exited, and its directory went with it.\n\n");

    if (chdir("/tmp") != 0)
        perror("chdir");
    print_cwd("parent, after its OWN chdir(\"/tmp\"):");
    printf("  -> changed. That is why cd must run inside the shell itself, with no fork.\n");
    return 0;
}
