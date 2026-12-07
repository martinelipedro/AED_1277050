/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Martineli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1069
Data        : 05/12/2026
Objetivo    : Contar os diamantes usando uma pilha
Dificuldade : -
-------------------------------------------------------------------------- */

#include <stdio.h>

#define MAXN 1000

int main()
{
    int t;
    scanf("%d", &t);

    while (t--)
    {
        char sand[MAXN + 1], stack[MAXN];
        int size = 0, diamonds = 0;
        scanf("%1000s", sand);

        for (int i = 0; sand[i] != '\0'; ++i)
        {
            if (sand[i] == '<')
                stack[size++] = sand[i];
            else if (sand[i] == '>' && size > 0 && stack[size - 1] == '<')
            {
                --size;
                ++diamonds;
            }
        }

        printf("%d\n", diamonds);
    }
}
