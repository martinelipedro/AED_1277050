/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Martineli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1557
Data        : 05/12/2026
Objetivo    : Gerar e imprimir uma matriz alocada dinamicamente
Dificuldade : -
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n;
    while (scanf("%d", &n) == 1 && n != 0)
    {
        int (*matrix)[n] = malloc(n * sizeof(*matrix));
        if (matrix == NULL)
            return 1;

        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < n; ++j) matrix[i][j] = 1 << (i + j);
        }

        int width = 1;
        for (int value = matrix[n - 1][n - 1]; value >= 10; value /= 10)
            ++width;

        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < n; ++j)
            {
                if (j > 0)
                    putchar(' ');
                printf("%*d", width, matrix[i][j]);
            }
            putchar('\n');
        }
        putchar('\n');

        free(matrix);
    }
}
