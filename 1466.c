/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Martineli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1466
Data        : 30/11/2026
Objetivo    : Percorrer uma árvore binária de busca por nível usando fila
Dificuldade : -
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>

typedef struct NODE_STRUCT {
    int value;
    struct NODE_STRUCT *left, *right;
} Node;

Node *insert(Node *root, int value)
{
    if (root == NULL)
    {
        root = malloc(sizeof(Node));
        root->value = value;
        root->left = root->right = NULL;
    }
    else if (value < root->value)
        root->left = insert(root->left, value);
    else
        root->right = insert(root->right, value);

    return root;
}

void printlevels(Node *root, int n)
{
    Node **queue = malloc(n * sizeof(Node *));
    int head = 0, tail = 0;
    if (root != NULL)
        queue[tail++] = root;

    while (head < tail)
    {
        Node *node = queue[head++];
        if (head > 1)
            putchar(' ');
        printf("%d", node->value);

        if (node->left != NULL)
            queue[tail++] = node->left;
        if (node->right != NULL)
            queue[tail++] = node->right;
    }

    for (int i = 0; i < tail; ++i) free(queue[i]);
    free(queue);
}

int main()
{
    int t;
    scanf("%d", &t);

    for (int c = 1; c <= t; ++c)
    {
        int n;
        Node *root = NULL;
        scanf("%d", &n);

        for (int i = 0; i < n; ++i)
        {
            int value;
            scanf("%d", &value);
            root = insert(root, value);
        }

        printf("Case %d:\n", c);
        printlevels(root, n);
        printf("\n\n");
    }
}
