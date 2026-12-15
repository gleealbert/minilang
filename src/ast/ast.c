
#include <stdio.h>
#include <stdlib.h>
#include "ast.h"

Node *mk_op(NodeKind k, Node *l, Node *r)
{
    Node *n = malloc(sizeof(Node));

    if (n == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    n->kind = k;
    n->left = l;
    n->right = r;
    n->name = NULL;
    n->value = 0;

    return n;
}

Node *mk_id(char *s)
{
    Node *n = malloc(sizeof(Node));

    if (n == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    n->kind = N_ID;
    n->left = NULL;
    n->right = NULL;
    n->name = s;
    n->value = 0;

    return n;
}

Node *mk_num(double value)
{
    Node *n = malloc(sizeof(Node));

    if (n == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }

    n->kind = N_NUM;
    n->left = NULL;
    n->right = NULL;
    n->name = NULL;
    n->value = value;

    return n;
}

void inorder(Node *n)
{
    if (n == NULL) {
        return;
    }

    if (n->kind == N_ID) {
        printf("%s", n->name);
        return;
    }

    if (n->kind == N_NUM) {
        printf("%g", n->value);
        return;
    }

    printf("(");
    inorder(n->left);
    

    printf(" %c ", "+-*/"[n->kind - N_ADD]);

    inorder(n->right);
    printf(")");
}
void free_ast(Node *n)
{
    if (n == NULL) {
        return;
    }

    /* Release the left subtree */
    free_ast(n->left);

    /* Release the right subtree */
    free_ast(n->right);

    /* Release the current node */
    free(n);
}