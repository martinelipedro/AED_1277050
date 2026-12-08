/* --------------------------------------------------------------------------
Disciplina  : Algortimo e Estrutura de Dados 2026S1
Nome        : Pedro Martineli
Linguagem   : C
Problema    : https://judge.beecrowd.com/pt/problems/view/1195
Data        : 30/11/2026
Objetivo    : percorrer binary search tree nas 3 ordens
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

void preorder(Node *root)
{
    if (root == NULL)
        return;

    printf(" %d", root->value);
    preorder(root->left);
    preorder(root->right);
}

void inorder(Node *root)
{
    if (root == NULL)
        return;

    inorder(root->left);
    printf(" %d", root->value);
    inorder(root->right);
}

void postorder(Node *root)
{
    if (root == NULL)
        return;

    postorder(root->left);
    postorder(root->right);
    printf(" %d", root->value);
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
    int t;
    scanf("%d", &t);

    for (int c = 1; c <= t; ++c)
    {
        int n;
        Node *root = NULL;
        scanf("%d", &n);

        while (n--)
        {
            int value;
            scanf("%d", &value);
            root = insert(root, value);
        }

        printf("Case %d:\nPre.:", c);
        preorder(root);
        printf("\nIn..:");
        inorder(root);
        printf("\nPost:");
        postorder(root);
        printf("\n\n");

        clear(root);
    }
}
