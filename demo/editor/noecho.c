#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

struct termios original;

void restore_terminal(void)
{
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &original);
    printf("\nterminal settings restored\n");
}

int main(void)
{
    if (tcgetattr(STDIN_FILENO, &original) == -1) {
        perror("tcgetattr (run this in a real terminal)");
        return 1;
    }
    atexit(restore_terminal);

    struct termios changed = original;
    changed.c_lflag &= ~(ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &changed);

    printf("ECHO is off (keys are not shown) and ICANON is off (no waiting for Enter).\n");
    printf("Press keys. q quits.\n\n");

    char c;
    while (read(STDIN_FILENO, &c, 1) == 1 && c != 'q') {
        if (c >= 32 && c < 127)
            printf("got '%c'  code %3d\n", c, c);
        else
            printf("got a special key, code %3d\n", c);
    }
    return 0;
}
