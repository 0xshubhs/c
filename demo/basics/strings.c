#include <stdio.h>
#include <string.h>

int main(void)
{
    char word[] = "shsh";

    printf("word = \"%s\"   strlen = %zu   sizeof = %zu\n", word, strlen(word), sizeof word);
    printf("sizeof is one more than strlen because of the hidden '\\0' at the end\n\n");

    for (size_t i = 0; i < sizeof word; i++) {
        if (word[i] == '\0')
            printf("word[%zu] = '\\0'  code %3d  at %p   <- the end marker\n", i, word[i], (void *)&word[i]);
        else
            printf("word[%zu] = '%c'   code %3d  at %p\n", i, word[i], word[i], (void *)&word[i]);
    }
    printf("the addresses go up by 1: the letters sit side by side in memory\n\n");

    printf("word   is the address of the first letter: %p   (print it with %%s)\n", (void *)word);
    printf("*word  is the first letter itself:         '%c'   (print it with %%c)\n\n", *word);

    word[2] = '\0';
    printf("after word[2] = '\\0';  printf shows \"%s\"   (it stops at the first '\\0')\n", word);
    return 0;
}
