/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Martineli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1194
Data        : 30/11/2026
Objetivo    : Obter o percurso pos, pre e inorder
Dificuldade : -
-------------------------------------------------------------------------- */

#include <stdio.h>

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
    int t, n;
    char pre[256], in[256];
    scanf("%d", &t);

    while (t--)
    {
        scanf("%d %255s %255s", &n, pre, in);
        postorder(pre, in, n);
        putchar('\n');
    }
}
