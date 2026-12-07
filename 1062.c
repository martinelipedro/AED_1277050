/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Martineli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1062
Data        : 30/11/2026
Objetivo    : Simular a passagem dos vagões com uma pilha
Dificuldade : -
-------------------------------------------------------------------------- */

#include <stdio.h>

#define MAXN 1000

int main()
{
    int n;

    while (scanf("%d", &n) == 1 && n != 0)
    {
        int order[MAXN], station[MAXN];

        while (scanf("%d", &order[0]) == 1 && order[0] != 0)
        {
            for (int i = 1; i < n; ++i) scanf("%d", &order[i]);

            int next = 1, size = 0, possible = 1;
            for (int i = 0; i < n; ++i)
            {
                while (next <= n && (size == 0 || station[size - 1] != order[i]))
                    station[size++] = next++;

                if (size == 0 || station[size - 1] != order[i])
                {
                    possible = 0;
                    break;
                }
                --size;
            }

            puts(possible ? "Yes" : "No");
        }

        putchar('\n');
    }
}
