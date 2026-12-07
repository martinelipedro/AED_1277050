/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Martineli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1081
Data        : 05/12/2026
Objetivo    : Mostrar as arestas do percurso em profundidade
Dificuldade : Difícil.
-------------------------------------------------------------------------- */

#include <stdio.h>

#define MAXV 20

int dfs(int v, int n, int depth, int adj[MAXV][MAXV], int visited[])
{
    visited[v] = 1;
    int printed = 0;

    for (int i = 0; i < n; ++i)
    {
        if (!adj[v][i])
            continue;

        printf("%*s%d-%d", 2 * depth, "", v, i);
        if (visited[i])
            putchar('\n');
        else
        {
            printf(" pathR(G,%d)\n", i);
            dfs(i, n, depth + 1, adj, visited);
        }
        printed = 1;
    }

    return printed;
}

int main()
{
    int t;
    scanf("%d", &t);

    for (int c = 1; c <= t; ++c)
    {
        int n, m;
        int adj[MAXV][MAXV] = {0};
        int visited[MAXV] = {0};
        scanf("%d %d", &n, &m);

        while (m--)
        {
            int a, b;
            scanf("%d %d", &a, &b);
            adj[a][b] = 1;
        }

        printf("Caso %d:\n", c);
        for (int i = 0; i < n; ++i)
        {
            if (!visited[i] && dfs(i, n, 1, adj, visited))
                putchar('\n');
        }
    }
}
