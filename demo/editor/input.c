#include <stdio.h>
#include <unistd.h>

int main(void)
{
    char c;

    printf("Type some letters, then press Enter. Type q then Enter to quit.\n");

    while (read(STDIN_FILENO, &c, 1) == 1 && c != 'q') {
        if (c == '\n')
            printf("  read() got '\\n'  (code 10, the Enter key)\n");
        else
            printf("  read() got '%c'   (code %d)\n", c, c);
    }

    printf("\nNotice: nothing arrived until you pressed Enter, and your letters showed\n");
    printf("on screen without this program printing them. The terminal did both.\n");
    printf("An editor needs every key the moment it is pressed. Next demo turns that off.\n");
    return 0;
}
