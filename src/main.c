#include <stdio.h>
#include "mymalloc.h"

int main() {
    int *a = (int*) my_malloc(sizeof(int) * 5);

    for (int i = 0; i < 5; i++)
        a[i] = i * 10;

    for (int i = 0; i < 5; i++)
        printf("%d ", a[i]);
    printf("\n");

    my_free(a);

    return 0;
}