#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int capacity = 4;
    int count = 0;
    int *numbers = malloc(capacity * sizeof(int));

    if (numbers == NULL) {
        fprintf(stderr, "malloc failed\n");
        return 1;
    }
    printf("malloc gave room for %d ints (%zu bytes) at %p\n\n", capacity, capacity * sizeof(int), (void *)numbers);

    for (int value = 10; value <= 100; value += 10) {
        if (count == capacity) {
            capacity *= 2;
            uintptr_t old_address = (uintptr_t)numbers;
            int *bigger = realloc(numbers, capacity * sizeof(int));
            if (bigger == NULL) {
                free(numbers);
                fprintf(stderr, "realloc failed\n");
                return 1;
            }
            numbers = bigger;
            if ((uintptr_t)numbers == old_address)
                printf("full at %d items -> realloc to %d slots, grew in place at %p\n", count, capacity, (void *)numbers);
            else
                printf("full at %d items -> realloc to %d slots, MOVED to %p\n", count, capacity, (void *)numbers);
        }
        numbers[count] = value;
        count++;
    }

    printf("\nstored %d numbers:", count);
    for (int i = 0; i < count; i++)
        printf(" %d", numbers[i]);
    printf("\n");
    printf("realloc may move the block or grow it in place; either way the old values are kept\n\n");

    free(numbers);
    printf("free(numbers) gave the memory back. Using numbers after this would be a bug.\n");
    return 0;
}
