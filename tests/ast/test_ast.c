
#include <stdio.h>
#include <assert.h>
#include "ast.h"

int main(void)
{
    /* Test 1: Left associativity: (a - b) - c */
    Node *tree = mk_op(
        N_SUB,
        mk_op(N_SUB, mk_id("a"), mk_id("b")),
        mk_id("c")
    );

    assert(tree->kind == N_SUB);
    assert(tree->left->kind == N_SUB);
    assert(tree->right->kind == N_ID);

    printf("Left associative expression: ");
    inorder(tree);
    printf("\n");

    /* Test 2: Right grouping: a - (b - c) */
    Node *tree2 = mk_op(
        N_SUB,
        mk_id("a"),
        mk_op(N_SUB, mk_id("b"), mk_id("c"))
    );

    assert(tree2->kind == N_SUB);
    assert(tree2->left->kind == N_ID);
    assert(tree2->right->kind == N_SUB);

    printf("Right grouped expression: ");
    inorder(tree2);
    printf("\n");

    /* Test 3: Numeric node */
    Node *number = mk_num(25);

    assert(number->kind == N_NUM);
    assert(number->value == 25);
    assert(number->left == NULL);
    assert(number->right == NULL);

    printf("Numeric node: ");
    inorder(number);
    printf("\n");

    /* Test 4: Multiplication inside addition */
    Node *tree3 = mk_op(
        N_ADD,
        mk_id("a"),
        mk_op(N_MUL, mk_id("b"), mk_id("c"))
    );

    assert(tree3->kind == N_ADD);
    assert(tree3->right->kind == N_MUL);

    printf("Multiplication inside addition: ");
    inorder(tree3);
    printf("\n");

    /* Release allocated memory */
    free_ast(tree);
    free_ast(tree2);
    free_ast(number);
    free_ast(tree3);

    printf("\nAll AST tests passed!\n");

    return 0;
}
