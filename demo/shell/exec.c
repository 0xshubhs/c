#include <stdio.h>
#include <unistd.h>

int main(void)
{
    char *args[] = {"ls", "-l", NULL};

    printf("my pid is %d. Calling execvp(\"%s\", args) now.\n", getpid(), args[0]);
    printf("If it works, this program is replaced by ls and never comes back.\n\n");
    fflush(stdout);

    execvp(args[0], args);

    perror("execvp failed");
    printf("still here? You only see this line when execvp FAILED.\n");
    return 1;
}
