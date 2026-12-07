/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Martineli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1148
Data        : 05/12/2026
Objetivo    : Calcular o menor tempo de entrega entre cidades
Dificuldade : Difícil.
-------------------------------------------------------------------------- */

#include <stdio.h>

#define MAXN 500
#define INF 1000000000

int dist[MAXN][MAXN];

void floyd(int n)
{
    for (int k = 0; k < n; ++k)
    {
        for (int i = 0; i < n; ++i)
        {
            int to_k = dist[i][k];
            if (to_k == INF)
                continue;

            for (int j = 0; j < n; ++j)
            {
                int cost = to_k + dist[k][j];
                if (cost < dist[i][j])
                    dist[i][j] = cost;
            }
        }
    }
}

int main()
{
    int n, m;
    while (scanf("%d %d", &n, &m) == 2 && n != 0)
    {
        for (int i = 0; i < n; ++i)
        {
            for (int j = 0; j < n; ++j) dist[i][j] = i == j ? 0 : INF;
        }

        while (m--)
        {
            int a, b, hours;
            scanf("%d %d %d", &a, &b, &hours);
            --a;
            --b;

            if (dist[b][a] != INF)
                dist[a][b] = dist[b][a] = 0;
            else if (hours < dist[a][b])
                dist[a][b] = hours;
        }

        floyd(n);

        int q;
        scanf("%d", &q);
        while (q--)
        {
            int a, b;
            scanf("%d %d", &a, &b);
            int cost = dist[a - 1][b - 1];
            if (cost == INF)
                puts("Nao e possivel entregar a carta");
            else
                printf("%d\n", cost);
        }
        putchar('\n');
    }
}
