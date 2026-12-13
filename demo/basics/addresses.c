#include <stdio.h>

int main(void)
{
    int age = 21;
    int *p = &age;

    printf("age        = %d\n", age);
    printf("&age       = %p   (where age lives in memory)\n", (void *)&age);
    printf("p          = %p   (p holds that same address)\n", (void *)p);
    printf("*p         = %d   (go to that address, read what is there)\n", *p);
    printf("sizeof age = %zu bytes, sizeof p = %zu bytes\n\n", sizeof age, sizeof p);

    *p = 99;
    printf("after  *p = 99;  age is now %d   (we changed age through p)\n", age);
    return 0;
}
