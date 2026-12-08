/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Martineli
Linguagem   : C++
Problema    : https://judge.beecrowd.com/pt/problems/view/1085
Data        : 05/12/2026
Objetivo    : Encontrar a menor tradução com Dijkstra
Dificuldade : Difícil.
-------------------------------------------------------------------------- */

#include <bits/stdc++.h>

using namespace std;

const int NO_INITIAL = 26;
const int INF = 1000000000;

typedef struct EDGE_STRUCT {
    int to, initial, length;
} Edge;

int get_language(map<string, int> &ids, const string &name)
{
    if (ids.count(name) == 0)
    {
        int id = ids.size();
        ids[name] = id;
    }

    return ids[name];
}

int dijkstra(const vector<vector<Edge>> &adj, int start, int end)
{
    vector<array<int, 27>> dist(adj.size());
    for (auto &row : dist) row.fill(INF);

    // Custo, idioma e inicial da última palavra.
    using State = tuple<int, int, int>;
    priority_queue<State, vector<State>, greater<State>> queue;
    dist[start][NO_INITIAL] = 0;
    queue.emplace(0, start, NO_INITIAL);

    while (!queue.empty())
    {
        auto [cost, u, initial] = queue.top();
        queue.pop();

        if (cost != dist[u][initial])
            continue;
        if (u == end)
            return cost;

        for (const Edge &edge : adj[u])
        {
            if (edge.initial == initial)
                continue;

            int next = cost + edge.length;
            if (next < dist[edge.to][edge.initial])
            {
                dist[edge.to][edge.initial] = next;
                queue.emplace(next, edge.to, edge.initial);
            }
        }
    }

    return -1;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m;
    while (cin >> m && m != 0)
    {
        map<string, int> ids;
        vector<vector<Edge>> adj(2 * m + 2);
        string a, b, word;

        cin >> a >> b;
        int start = get_language(ids, a);
        int end = get_language(ids, b);

        while (m--)
        {
            cin >> a >> b >> word;
            int u = get_language(ids, a);
            int v = get_language(ids, b);
            int initial = word[0] - 'a';
            int length = word.size();
            adj[u].push_back({v, initial, length});
            adj[v].push_back({u, initial, length});
        }

        int answer = dijkstra(adj, start, end);
        if (answer == -1)
            cout << "impossivel\n";
        else
            cout << answer << '\n';
    }
}
