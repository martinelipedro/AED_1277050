/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Martineli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1610
Data        : 17/11/2026
Objetivo    : Detectar ciclos de dependências com busca em profundidade
Dificuldade : -
-------------------------------------------------------------------------- */

#include <stdio.h>

#define MAXN 10001
#define MAXM 30000

typedef struct EDGE_STRUCT {
    int to, next;
} Edge;

Edge edges[MAXM];
int adj[MAXN];
int state[MAXN];

int cycle(int current)
{
    state[current] = 1;

    for (int i = adj[current]; i != -1; i = edges[i].next)
    {
        int next = edges[i].to;
        if (state[next] == 1)
            return 1;

        if (state[next] == 0 && cycle(next))
            return 1;
    }

    state[current] = 2;
    return 0;
}

int main()
{
    int t;
    scanf("%d", &t);

    while (t--)
    {
        int n, m;
        int hasCycle = 0;
        scanf("%d %d", &n, &m);

        for (int i = 1; i <= n; i++)
        {
            adj[i] = -1;
            state[i] = 0;
        }

        for (int i = 0; i < m; i++)
        {
            int a, b;
            scanf("%d %d", &a, &b);
            edges[i].to = b;
            edges[i].next = adj[a];
            adj[a] = i;
        }

        for (int i = 1; i <= n && !hasCycle; i++)
        {
            if (state[i] == 0)
                hasCycle = cycle(i);
        }

        printf("%s\n", hasCycle ? "SIM" : "NAO");
    }

    return 0;
}
