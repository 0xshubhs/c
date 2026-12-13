#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

#define CTRL_KEY(k) ((k) & 0x1f)

struct termios original;

void restore_terminal(void)
{
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &original);
}

void enable_raw_mode(void)
{
    if (tcgetattr(STDIN_FILENO, &original) == -1) {
        perror("tcgetattr (run this in a real terminal)");
        exit(1);
    }
    atexit(restore_terminal);

    struct termios raw = original;
    raw.c_iflag &= ~(BRKINT | ICRNL | INPCK | ISTRIP | IXON);
    raw.c_oflag &= ~(OPOST);
    raw.c_cflag |= CS8;
    raw.c_lflag &= ~(ECHO | ICANON | IEXTEN | ISIG);
    raw.c_cc[VMIN] = 1;
    raw.c_cc[VTIME] = 0;
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

int main(void)
{
    enable_raw_mode();

    printf("Full raw mode. Ctrl-C and Ctrl-Z no longer stop this program.\r\n");
    printf("Try: letters, Enter, Backspace, Tab, Ctrl-A, Ctrl-C, Ctrl-S, the arrow keys.\r\n");
    printf("Ctrl-Q quits.\r\n\r\n");

    char c;
    while (read(STDIN_FILENO, &c, 1) == 1) {
        if (c == CTRL_KEY('q'))
            break;
        if (c == 27)
            printf("%3d  ESC: the start of a special key, more bytes follow\r\n", c);
        else if (c >= 1 && c <= 26)
            printf("%3d  Ctrl-%c\r\n", c, c + 'A' - 1);
        else if (iscntrl((unsigned char)c))
            printf("%3d  control byte\r\n", c);
        else
            printf("%3d  '%c'\r\n", c, c);
    }

    printf("\r\nbye\r\n");
    return 0;
}
