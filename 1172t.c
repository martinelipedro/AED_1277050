#include <stdio.h>
#include <stdlib.h>

int main()
{
    int *X = (int *)malloc(10 * sizeof(int));
    for (int i = 0; i < 10; ++i) scanf("%d", (X + i));
    for (int i = 0; i < 10; ++i)
    {
        if (*(X + i) <= 0)
            *(X + i) = 1;
        printf("X[%d] = %d\n", i, *(X + i));
    }
}