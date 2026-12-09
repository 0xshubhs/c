
#include <stdio.h>

void try(void) {
    // C ESCAPE SEQUENCES
    // 1. \n - Newline
    printf("Hello\nWorld\n");

    // 2. \t - Horizontal Tab
    printf("Gives a tab in\tthe text\n");
    printf("Name:\tShubham\n");

    // 3. \r - Carriage Return
    // Moves cursor to the beginning of the line
    printf("Hello World\rHi\n");

    // 4. \b - Backspace
    // Moves cursor one position backward
    printf("ABC\bD\n");

    // 5. \a - Alert / Bell
    printf("Alert sound: \a\n");

    // 6. \f - Form Feed
    printf("Hello\fWorld\n");

    // 7. \v - Vertical Tab
    printf("Hello\vWorld\n");

    // 8. \\ - Backslash
    printf("Path: C:\\Users\\Shubham\n");

    // 9. \' - Single Quote
    printf("Single quote: \'\n");

    // 10. \" - Double Quote
    printf("He said: \"Hello!\"\n");

    // 11. \? - Question Mark
    printf("Question mark: \?\n");

    // ===============================
    // NUMERIC ESCAPE SEQUENCES
    // ===============================

    // 12. \0 - Null Character (Octal)
    char text[] = "Hello";
    printf("Null character value: %d\n", text[5]);
    printf("Before\0After\n"); // Prints only "Before"

    // Octal escape (1-3 digits)
    printf("Octal \\101: \101\n"); // A

    // 13. \x - Hexadecimal Escape
    printf("Hex \\x41: \x41\n"); // A
    printf("Hex \\x42: \x42\n"); // B
    printf("Hex \\x30: \x30\n"); // 0

    // ===============================
    // UNICODE ESCAPE SEQUENCES
    // ===============================

    // 14. \u - 4 hexadecimal digits
    printf("Unicode alpha: \u03B1\n");

    // 15. \U - 8 hexadecimal digits
    printf("Unicode emoji: \U0001F600\n");

    // ===============================
    // ASCII CONTROL CHARACTER
    // ===============================

    // ASCII ESC character (decimal 27)
    printf("ESC value: %d\n", '\x1B');
}


int main(void) {
    printf("Hello, World!\n");
    int a;
    // scanf("%d", &a);
    // printf("you entered bitch %d\n", a);
    printf("starting the era\n");
    try();
    return 0;
}

// if you write #define someshit 2999 - it gives out the stortage to this varibal eand it should be written before the func block it shoulda be used lmao , maybe for it to give a 
// and frantically it gives that much storage to that var , 