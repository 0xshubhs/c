#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

struct abuf {
    char *data;
    int len;
};

void ab_append(struct abuf *ab, const char *s, int n)
{
    char *bigger = realloc(ab->data, ab->len + n);
    if (bigger == NULL)
        return;
    memcpy(bigger + ab->len, s, n);
    ab->data = bigger;
    ab->len += n;
}

int main(void)
{
    struct abuf ab = {NULL, 0};
    int pieces = 0;

    ab_append(&ab, "\x1b[2J\x1b[H", 7);
    pieces++;

    for (int row = 1; row <= 10; row++) {
        char line[64];
        int n = snprintf(line, sizeof line, "~  row %d\n", row);
        ab_append(&ab, line, n);
        pieces++;
    }

    const char *msg = "\nThe whole screen above was built in memory first.\n";
    ab_append(&ab, msg, strlen(msg));
    pieces++;

    ssize_t sent = write(STDOUT_FILENO, ab.data, ab.len);
    printf("%d small pieces were joined into %d bytes and sent with ONE write() (it returned %zd).\n",
           pieces, ab.len, sent);
    printf("Many small writes make the screen flicker while it redraws. One big write does not.\n");

    free(ab.data);
    return 0;
}
