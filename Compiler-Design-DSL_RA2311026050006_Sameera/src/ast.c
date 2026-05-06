#include "ast.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

struct ASTNode* create_node(char* type, struct ASTNode* left, struct ASTNode* right, char* value) {
    struct ASTNode* node = (struct ASTNode*)malloc(sizeof(struct ASTNode));
    node->type = strdup(type);
    node->left = left;
    node->right = right;
    node->value = value ? strdup(value) : NULL;
    return node;
}

struct ASTNode* create_leaf(char* value) {
    struct ASTNode* node = (struct ASTNode*)malloc(sizeof(struct ASTNode));
    node->type = strdup("id");
    node->value = strdup(value);
    node->left = NULL;
    node->right = NULL;
    return node;
}

struct ASTNode* create_num_leaf(int value) {
    char buf[32];
    sprintf(buf, "%d", value);
    struct ASTNode* node = (struct ASTNode*)malloc(sizeof(struct ASTNode));
    node->type = strdup("num");
    node->value = strdup(buf);
    node->left = NULL;
    node->right = NULL;
    return node;
}
