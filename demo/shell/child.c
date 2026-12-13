#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>

int main(void)
{
    int number = 10;

    printf("number starts at %d, then we fork\n\n", number);
    fflush(stdout);

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        number = number + 5;
        printf("CHILD : fork gave me 0.      my pid %d, my parent is %d, number = %d\n",
               getpid(), getppid(), number);
    } else {
        number = number * 100;
        printf("PARENT: fork gave me %d.  my pid %d,                  number = %d\n",
               (int)pid, getpid(), number);
        wait(NULL);
        printf("\nsame variable, two different values: each process has its own copy of memory\n");
    }
    return 0;
}
