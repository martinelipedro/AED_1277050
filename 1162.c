/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Martineli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1162
Data        : 05/12/2026
Objetivo    : Contar trocas entre vagões vizinhos
Dificuldade : -
-------------------------------------------------------------------------- */

#include <stdio.h>

#define MAXN 50

int main()
{
    int t;
    scanf("%d", &t);

    while (t--)
    {
        int n, train[MAXN], swaps = 0;
        scanf("%d", &n);
        for (int i = 0; i < n; ++i) scanf("%d", &train[i]);

        for (int end = n - 1; end > 0; --end)
        {
            for (int i = 0; i < end; ++i)
            {
                if (train[i] > train[i + 1])
                {
                    int value = train[i];
                    train[i] = train[i + 1];
                    train[i + 1] = value;
                    ++swaps;
                }
            }
        }

        printf("Optimal train swapping takes %d swaps.\n", swaps);
    }
}
