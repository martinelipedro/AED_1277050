/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Martineli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1025
Data        : 05/12/2026
Objetivo    : Ordenar os mármores e buscar a primeira ocorrência
Dificuldade : -
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

#define MAXN 10000

int compare(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

int getpos(int n, int *marbles, int value)
{
    int l = 0, r = n;
    while (l < r)
    {
        int m = (l + r) / 2;
        if (marbles[m] < value)
            l = m + 1;
        else
            r = m;
    }

    return l;
}

int main()
{
    int n, q, c = 0;
    int marbles[MAXN];

    while (scanf("%d %d", &n, &q) == 2 && n != 0)
    {
        for (int i = 0; i < n; ++i) scanf("%d", &marbles[i]);
        qsort(marbles, n, sizeof(int), compare);

        printf("CASE# %d:\n", ++c);
        while (q--)
        {
            int value;
            scanf("%d", &value);
            int pos = getpos(n, marbles, value);

            if (pos < n && marbles[pos] == value)
                printf("%d found at %d\n", value, pos + 1);
            else
                printf("%d not found\n", value);
        }
    }
}
