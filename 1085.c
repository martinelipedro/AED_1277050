/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Martineli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1085
Data        : 05/12/2026
Objetivo    : Encontrar a menor tradução com Dijkstra
Dificuldade : Difícil.
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <string.h>

#define MAXM 2000
#define MAXLANG (2 * MAXM + 2)
#define TABLE_SIZE 8192
#define NO_INITIAL 26
#define INF 1000000000

typedef struct Edge
{
    int to, initial, length, next;
} Edge;

typedef struct State
{
    int language, initial, cost;
} State;

char names[MAXLANG][51];
int table[TABLE_SIZE], head[MAXLANG], languages;
Edge edges[2 * MAXM];
int edge_count;

State heap[2 * MAXM * 26 + 1];
int heap_size;

int get_language(const char *name)
{
    unsigned int slot = 0;
    for (int i = 0; name[i] != '\0'; ++i)
        slot = (31 * slot + (unsigned char)name[i]) % TABLE_SIZE;

    while (table[slot] != 0)
    {
        int id = table[slot] - 1;
        if (strcmp(names[id], name) == 0)
            return id;
        slot = (slot + 1) % TABLE_SIZE;
    }

    int id = languages++;
    table[slot] = id + 1;
    strcpy(names[id], name);
    head[id] = -1;
    return id;
}

void add_edge(int from, int to, int initial, int length)
{
    edges[edge_count] = (Edge){to, initial, length, head[from]};
    head[from] = edge_count++;
}

void push(State state)
{
    int i = heap_size++;
    while (i > 0)
    {
        int parent = (i - 1) / 2;
        if (heap[parent].cost <= state.cost)
            break;
        heap[i] = heap[parent];
        i = parent;
    }
    heap[i] = state;
}

State pop()
{
    State first = heap[0], last = heap[--heap_size];
    int i = 0;

    while (2 * i + 1 < heap_size)
    {
        int child = 2 * i + 1;
        if (child + 1 < heap_size && heap[child + 1].cost < heap[child].cost)
            ++child;
        if (last.cost <= heap[child].cost)
            break;
        heap[i] = heap[child];
        i = child;
    }
    heap[i] = last;
    return first;
}

int dijkstra(int start, int end)
{
    static int dist[MAXLANG][27];
    for (int i = 0; i < languages; ++i)
    {
        for (int j = 0; j < 27; ++j) dist[i][j] = INF;
    }

    heap_size = 0;
    dist[start][NO_INITIAL] = 0;
    push((State){start, NO_INITIAL, 0});

    while (heap_size > 0)
    {
        State current = pop();
        if (current.cost != dist[current.language][current.initial])
            continue;
        if (current.language == end)
            return current.cost;

        for (int i = head[current.language]; i != -1; i = edges[i].next)
        {
            Edge edge = edges[i];
            if (edge.initial == current.initial)
                continue;

            int cost = current.cost + edge.length;
            if (cost < dist[edge.to][edge.initial])
            {
                dist[edge.to][edge.initial] = cost;
                push((State){edge.to, edge.initial, cost});
            }
        }
    }

    return -1;
}

int main()
{
    int m;
    while (scanf("%d", &m) == 1 && m != 0)
    {
        char a[51], b[51], word[51];
        memset(table, 0, sizeof(table));
        languages = edge_count = 0;

        scanf("%50s %50s", a, b);
        int start = get_language(a);
        int end = get_language(b);
        while (m--)
        {
            scanf("%50s %50s %50s", a, b, word);
            int u = get_language(a);
            int v = get_language(b);
            int initial = word[0] - 'a';
            int length = strlen(word);
            add_edge(u, v, initial, length);
            add_edge(v, u, initial, length);
        }

        int answer = dijkstra(start, end);
        if (answer == -1)
            puts("impossivel");
        else
            printf("%d\n", answer);
    }
}
