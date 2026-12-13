#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

#define CTRL_KEY(k) ((k) & 0x1f)

enum keys {
    ARROW_LEFT = 1000,
    ARROW_RIGHT,
    ARROW_UP,
    ARROW_DOWN
};

struct abuf {
    char *data;
    int len;
};

struct termios original;
int screen_rows;
int screen_cols;
int cx = 0;
int cy = 0;

void ab_append(struct abuf *ab, const char *s, int n)
{
    char *bigger = realloc(ab->data, ab->len + n);
    if (bigger == NULL)
        return;
    memcpy(bigger + ab->len, s, n);
    ab->data = bigger;
    ab->len += n;
}

void restore_terminal(void)
{
    if (write(STDOUT_FILENO, "\x1b[2J\x1b[H", 7) == -1)
        perror("write");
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
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 1;
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

int read_key(void)
{
    char c;
    while (read(STDIN_FILENO, &c, 1) != 1)
        ;

    if (c != 27)
        return c;

    char seq[2];
    if (read(STDIN_FILENO, &seq[0], 1) != 1)
        return 27;
    if (read(STDIN_FILENO, &seq[1], 1) != 1)
        return 27;

    if (seq[0] == '[') {
        switch (seq[1]) {
        case 'A': return ARROW_UP;
        case 'B': return ARROW_DOWN;
        case 'C': return ARROW_RIGHT;
        case 'D': return ARROW_LEFT;
        }
    }
    return 27;
}

void draw_screen(void)
{
    struct abuf ab = {NULL, 0};

    ab_append(&ab, "\x1b[?25l", 6);
    ab_append(&ab, "\x1b[H", 3);

    for (int y = 0; y < screen_rows - 1; y++) {
        ab_append(&ab, "~", 1);
        ab_append(&ab, "\x1b[K\r\n", 5);
    }

    char status[160];
    int n = snprintf(status, sizeof status,
                     " arrows or wasd move, q quits | cursor row %d, col %d | screen %d x %d",
                     cy + 1, cx + 1, screen_cols, screen_rows);
    if (n > (int)sizeof status - 1)
        n = sizeof status - 1;
    if (n > screen_cols)
        n = screen_cols;

    ab_append(&ab, "\x1b[7m", 4);
    ab_append(&ab, status, n);
    for (int i = n; i < screen_cols; i++)
        ab_append(&ab, " ", 1);
    ab_append(&ab, "\x1b[0m", 4);

    char move[32];
    int m = snprintf(move, sizeof move, "\x1b[%d;%dH", cy + 1, cx + 1);
    ab_append(&ab, move, m);
    ab_append(&ab, "\x1b[?25h", 6);

    if (write(STDOUT_FILENO, ab.data, ab.len) == -1)
        perror("write");
    free(ab.data);
}

int main(void)
{
    struct winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1 || ws.ws_col == 0) {
        fprintf(stderr, "could not get the window size (run this in a real terminal)\n");
        return 1;
    }
    screen_rows = ws.ws_row;
    screen_cols = ws.ws_col;

    enable_raw_mode();

    while (1) {
        draw_screen();
        int key = read_key();

        if (key == 'q' || key == CTRL_KEY('q'))
            break;

        switch (key) {
        case ARROW_LEFT:
        case 'a':
            if (cx > 0)
                cx--;
            break;
        case ARROW_RIGHT:
        case 'd':
            if (cx < screen_cols - 1)
                cx++;
            break;
        case ARROW_UP:
        case 'w':
            if (cy > 0)
                cy--;
            break;
        case ARROW_DOWN:
        case 's':
            if (cy < screen_rows - 2)
                cy++;
            break;
        }
    }
    return 0;
}
