/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Martineli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1191
Data        : 30/11/2026
Objetivo    : Obter o percurso pós-ordem a partir de preorder e em order
Dificuldade : -
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <string.h>

void postorder(char *pre, char *in, int n)
{
    if (n == 0)
        return;

    int left = 0;
    while (in[left] != pre[0]) ++left;

    postorder(pre + 1, in, left);
    postorder(pre + left + 1, in + left + 1, n - left - 1);
    putchar(pre[0]);
}

int main()
{
    char pre[256], in[256];

    while (scanf("%255s %255s", pre, in) == 2)
    {
        postorder(pre, in, strlen(pre));
        putchar('\n');
    }
}
