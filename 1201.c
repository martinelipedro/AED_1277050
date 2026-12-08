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

typedef struct NODE_STRUCT {
    int value;
    struct NODE_STRUCT *left, *right;
} Node;

Node *search(Node *root, int value)
{
    if (root == NULL || root->value == value)
        return root;
    if (value < root->value)
        return search(root->left, value);
    return search(root->right, value);
}

Node *insert(Node *root, int value)
{
    if (root == NULL)
    {
        root = malloc(sizeof(Node));
        if (root == NULL)
            exit(EXIT_FAILURE);
        root->value = value;
        root->left = root->right = NULL;
    }
    else if (value < root->value)
        root->left = insert(root->left, value);
    else if (value > root->value)
        root->right = insert(root->right, value);

    return root;
}

Node *erase(Node *root, int value)
{
    if (root == NULL)
        return NULL;

    if (value < root->value)
        root->left = erase(root->left, value);
    else if (value > root->value)
        root->right = erase(root->right, value);
    else
    {
        if (root->left == NULL || root->right == NULL)
        {
            Node *child = root->left != NULL ? root->left : root->right;
            free(root);
            return child;
        }

        Node *previous = root->left;
        while (previous->right != NULL) previous = previous->right;

        root->value = previous->value;
        root->left = erase(root->left, previous->value);
    }

    return root;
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
            root = insert(root, value);
        }
        else if (strcmp(command, "R") == 0)
        {
            scanf("%d", &value);
            root = erase(root, value);
        }
        else if (strcmp(command, "P") == 0)
        {
            scanf("%d", &value);
            printf("%d %s\n", value, search(root, value) ? "existe" : "nao existe");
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
