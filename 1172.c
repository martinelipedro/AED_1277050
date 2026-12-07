/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Martineli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1172
Data        : 05/12/2026
Objetivo    : Substituir os valores usando ponteiros
Dificuldade : -
-------------------------------------------------------------------------- */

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