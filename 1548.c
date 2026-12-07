/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Martineli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1548
Data        : 05/12/2026
Objetivo    : Contar quem manteve a posição após ordenar a fila
Dificuldade : -
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

#define MAXN 1000

int compare(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x < y) - (x > y);
}

int main()
{
    int t;
    scanf("%d", &t);

    while (t--)
    {
        int n, grades[MAXN], sorted[MAXN], same = 0;
        scanf("%d", &n);
        for (int i = 0; i < n; ++i)
        {
            scanf("%d", &grades[i]);
            sorted[i] = grades[i];
        }

        qsort(sorted, n, sizeof(int), compare);
        for (int i = 0; i < n; ++i)
        {
            if (grades[i] == sorted[i])
                ++same;
        }

        printf("%d\n", same);
    }
}
