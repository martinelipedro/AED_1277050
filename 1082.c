/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Martineli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1082
Data        : 30/11/2026
Objetivo    : Encontrar os componentes conexos com busca em profundidade
Dificuldade : -
-------------------------------------------------------------------------- */

#include <stdio.h>

#define MAXV 26

void dfs(int v, int n, int adj[MAXV][MAXV], int visited[], int component[])
{
    visited[v] = 1;
    component[v] = 1;

    for (int i = 0; i < n; ++i)
    {
        if (adj[v][i] && !visited[i])
            dfs(i, n, adj, visited, component);
    }
}

int main()
{
    int t;
    scanf("%d", &t);

    for (int c = 1; c <= t; ++c)
    {
        int n, m, total = 0;
        int adj[MAXV][MAXV] = {0};
        int visited[MAXV] = {0};
        scanf("%d %d", &n, &m);

        while (m--)
        {
            char a, b;
            scanf(" %c %c", &a, &b);
            adj[a - 'a'][b - 'a'] = adj[b - 'a'][a - 'a'] = 1;
        }

        printf("Case #%d:\n", c);
        for (int i = 0; i < n; ++i)
        {
            if (visited[i])
                continue;

            int component[MAXV] = {0};
            dfs(i, n, adj, visited, component);
            for (int j = 0; j < n; ++j)
            {
                if (component[j])
                    printf("%c,", 'a' + j);
            }
            putchar('\n');
            ++total;
        }

        printf("%d connected components\n\n", total);
    }
}
