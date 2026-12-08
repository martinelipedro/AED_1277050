/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Martineli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1256
Data        : 05/12/2026
Objetivo    : Tratar colisões em uma tabela hash com listas encadeadas
Dificuldade : -
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct NODE_STRUCT {
    int value;
    struct NODE_STRUCT *next;
} Node;

int main()
{
    int t;
    scanf("%d", &t);

    while (t--)
    {
        int m, n;
        scanf("%d %d", &m, &n);

        Node **head = calloc(m, sizeof(Node *));
        Node **tail = calloc(m, sizeof(Node *));
        Node *nodes = malloc(n * sizeof(Node));
        if (head == NULL || tail == NULL || (n > 0 && nodes == NULL))
        {
            free(head);
            free(tail);
            free(nodes);
            return 1;
        }

        for (int i = 0; i < n; ++i)
        {
            Node *node = &nodes[i];
            scanf("%d", &node->value);
            node->next = NULL;
            int bucket = node->value % m;

            if (head[bucket] == NULL)
                head[bucket] = node;
            else
                tail[bucket]->next = node;
            tail[bucket] = node;
        }

        for (int i = 0; i < m; ++i)
        {
            printf("%d -> ", i);
            for (Node *node = head[i]; node != NULL; node = node->next)
                printf("%d -> ", node->value);
            puts("\\");
        }
        if (t > 0)
            putchar('\n');

        free(head);
        free(tail);
        free(nodes);
    }
}
