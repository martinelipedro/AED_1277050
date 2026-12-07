/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Martineli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1076
Data        : 30/11/2026
Objetivo    : Contar os movimentos do labirinto com busca em profundidade
Dificuldade : -
-------------------------------------------------------------------------- */

#include <stdio.h>

#define MAXV 49

int dfs(int start, int n, int adj[MAXV][MAXV], int visited[])
{
    visited[start] = 1;
    int moves = 0;

    for (int i = 0; i < n; ++i)
    {
        if (adj[start][i] && !visited[i])
            moves += 2 + dfs(i, n, adj, visited);
    }

    return moves;
}

int main()
{
    int t;
    scanf("%d", &t);

    while (t--)
    {
        int start, n, m;
        int adj[MAXV][MAXV] = {0};
        int visited[MAXV] = {0};
        scanf("%d %d %d", &start, &n, &m);

        while (m--)
        {
            int a, b;
            scanf("%d %d", &a, &b);
            adj[a][b] = adj[b][a] = 1;
        }

        printf("%d\n", dfs(start, n, adj, visited));
    }
}
