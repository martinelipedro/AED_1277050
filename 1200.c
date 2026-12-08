/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Martineli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1200
Data        : 30/11/2026
Objetivo    : implementacao de uma árvore binária de busca
Dificuldade : -
-------------------------------------------------------------------------- */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct NODE_STRUCT {
    char value;
    struct NODE_STRUCT *left, *right;
} Node;

Node *insert(Node *root, char value)
{
    if (root == NULL)
    {
        root = malloc(sizeof(Node));
        root->value = value;
        root->left = root->right = NULL;
    }
    else if (value < root->value)
        root->left = insert(root->left, value);
    else if (value > root->value)
        root->right = insert(root->right, value);

    return root;
}

int search(Node *root, char value)
{
    while (root != NULL)
    {
        if (value == root->value)
            return 1;
        if (value < root->value)
            root = root->left;
        else
            root = root->right;
    }

    return 0;
}

void printvalue(char value, int *first)
{
    if (!*first)
        putchar(' ');
    putchar(value);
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
    char command[8], value;
    Node *root = NULL;

    while (scanf("%7s", command) == 1)
    {
        if (strcmp(command, "I") == 0)
        {
            scanf(" %c", &value);
            root = insert(root, value);
        }
        else if (strcmp(command, "P") == 0)
        {
            scanf(" %c", &value);
            printf("%c %s\n", value, search(root, value) ? "existe" : "nao existe");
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
