/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Martineli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1201
Data        : 05/12/2026
Objetivo    : Inserir, buscar, remover e percorrer uma árvore binária de busca
Dificuldade : -
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node
{
    int value;
    struct Node *left, *right;
} Node;

Node **find(Node **root, int value)
{
    while (*root != NULL && (*root)->value != value)
    {
        if (value < (*root)->value)
            root = &(*root)->left;
        else
            root = &(*root)->right;
    }
    return root;
}

void insert(Node **root, int value)
{
    Node **place = find(root, value);
    if (*place != NULL)
        return;

    Node *node = malloc(sizeof(Node));
    if (node == NULL)
        exit(EXIT_FAILURE);

    node->value = value;
    node->left = node->right = NULL;
    *place = node;
}

void erase(Node **root, int value)
{
    Node **place = find(root, value);
    Node *node = *place;
    if (node == NULL)
        return;

    if (node->left != NULL && node->right != NULL)
    {
        Node **previous = &node->left;
        while ((*previous)->right != NULL) previous = &(*previous)->right;

        node->value = (*previous)->value;
        place = previous;
        node = *place;
    }

    *place = node->left != NULL ? node->left : node->right;
    free(node);
}

void printvalue(int value, int *first)
{
    if (!*first)
        putchar(' ');
    printf("%d", value);
    *first = 0;
}

void printtree(Node *root, char order, int *first)
{
    if (root == NULL)
        return;

    if (order == 'P')
        printvalue(root->value, first);
    printtree(root->left, order, first);
    if (order == 'I')
        printvalue(root->value, first);
    printtree(root->right, order, first);
    if (order == 'O')
        printvalue(root->value, first);
}

void clear(Node *root)
{
    if (root == NULL)
        return;

    clear(root->left);
    clear(root->right);
    free(root);
}

int main()
{
    char command[8];
    int value;
    Node *root = NULL;

    while (scanf("%7s", command) == 1)
    {
        if (strcmp(command, "I") == 0)
        {
            scanf("%d", &value);
            insert(&root, value);
        }
        else if (strcmp(command, "R") == 0)
        {
            scanf("%d", &value);
            erase(&root, value);
        }
        else if (strcmp(command, "P") == 0)
        {
            scanf("%d", &value);
            printf("%d %s\n", value, *find(&root, value) ? "existe" : "nao existe");
        }
        else
        {
            int first = 1;
            char order = command[0];
            if (strcmp(command, "POSFIXA") == 0)
                order = 'O';
            printtree(root, order, &first);
            putchar('\n');
        }
    }

    clear(root);
}
