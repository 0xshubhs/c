#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

int main(int argc, char **argv)
{
    printf("ctexteditor: nothing here yet. Open starter.c to see the plan.\n");
    if (argc > 1)
        printf("you asked to open: %s\n", argv[1]);
    return 0;
}
