/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Martineli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1123
Data        : 30/11/2026
Objetivo    : Encontrar o menor custo respeitando a rota com Dijkstra
Dificuldade : -
-------------------------------------------------------------------------- */

#include <stdio.h>

#define MAXN 250
#define INF 1000000000

int dijkstra(int n, int route, int start, int cost[MAXN][MAXN])
{
    int dist[MAXN], visited[MAXN] = {0};
    for (int i = 0; i < n; ++i) dist[i] = INF;
    dist[start] = 0;

    for (int i = 0; i < n; ++i)
    {
        int u = -1;
        for (int v = 0; v < n; ++v)
        {
            if (!visited[v] && (u == -1 || dist[v] < dist[u]))
                u = v;
        }

        if (u == route - 1)
            break;

        visited[u] = 1;
        for (int v = 0; v < n; ++v)
        {
            // Dentro da rota, só dá para seguir para a próxima cidade.
            if (cost[u][v] == -1 || (u < route && v != u + 1))
                continue;

            int next = dist[u] + cost[u][v];
            if (next < dist[v])
                dist[v] = next;
        }
    }

    return dist[route - 1];
}

int main()
{
    int n, m, route, start;
    int cost[MAXN][MAXN];

    while (scanf("%d %d %d %d", &n, &m, &route, &start) == 4 && n != 0)
    {
        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < n; ++j) cost[i][j] = -1;
        }

        while (m--)
        {
            int a, b, toll;
            scanf("%d %d %d", &a, &b, &toll);
            cost[a][b] = cost[b][a] = toll;
        }

        printf("%d\n", dijkstra(n, route, start, cost));
    }
}
