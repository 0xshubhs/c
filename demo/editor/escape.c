#include <stdio.h>

int main(void)
{
    printf("\x1b[2J");
    printf("\x1b[H");
    printf("ESC[2J cleared the screen. ESC[H moved the cursor to row 1, column 1.\n\n");

    printf("\x1b[1m" "bold" "\x1b[0m" "   ");
    printf("\x1b[4m" "underline" "\x1b[0m" "   ");
    printf("\x1b[7m" "inverted" "\x1b[0m" "   ");
    printf("\x1b[31m" "red" "\x1b[0m" "   ");
    printf("\x1b[32m" "green" "\x1b[0m" "   ");
    printf("<- each one ends with ESC[0m to go back to normal\n");

    printf("\x1b[8;30H");
    printf("<- ESC[8;30H put me at row 8, column 30");

    printf("\x1b[11;1H");
    printf("Each command is just bytes: ESC (code 27, written \\x1b in C), then '[', then letters.\n");
    printf("An editor draws its whole screen with these: clear, move, write text, move cursor.\n");
    return 0;
}
