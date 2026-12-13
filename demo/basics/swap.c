#include <stdio.h>

void swap_copies(int a, int b)
{
    int tmp = a;
    a = b;
    b = tmp;
    printf("  inside swap_copies:  a=%d  b=%d\n", a, b);
}

void swap_real(int *a, int *b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
    printf("  inside swap_real:   *a=%d *b=%d\n", *a, *b);
}

int main(void)
{
    int x = 1;
    int y = 2;

    printf("start: x=%d y=%d\n\n", x, y);

    swap_copies(x, y);
    printf("after swap_copies(x, y):   x=%d y=%d   <- unchanged, the function got copies\n\n", x, y);

    swap_real(&x, &y);
    printf("after swap_real(&x, &y):   x=%d y=%d   <- swapped, the function got addresses\n", x, y);
    return 0;
}
