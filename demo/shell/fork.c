#include <stdio.h>
#include <unistd.h>

int main(void)
{
    printf("before fork: there is one process, pid %d\n", getpid());
    fflush(stdout);

    pid_t pid = fork();

    printf("after fork: fork returned %d, my pid is %d\n", (int)pid, getpid());

    sleep(1);
    return 0;
}
