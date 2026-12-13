#include <stdio.h>
#include <sys/ioctl.h>
#include <unistd.h>

int main(void)
{
    struct winsize ws;

    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1 || ws.ws_col == 0) {
        fprintf(stderr, "could not get the window size (is this a real terminal?)\n");
        return 1;
    }

    printf("your terminal is %d columns wide and %d rows tall\n", ws.ws_col, ws.ws_row);
    printf("resize the window and run me again.\n");
    printf("An editor needs this to know how many lines of the file fit on screen.\n");
    return 0;
}
