
#ifndef AST_H
#define AST_H

typedef enum {
    N_NUM,
    N_ID,
    N_ADD,
    N_SUB,
    N_MUL,
    N_DIV
} NodeKind;

typedef struct Node Node;

struct Node {
    NodeKind kind;
    Node *left;
    Node *right;
    char *name;
    double value;
};

Node *mk_op(NodeKind k, Node *l, Node *r);
Node *mk_id(char *s);
Node *mk_num(double value);
void inorder(Node *n);
void free_ast(Node *n);

#endif
