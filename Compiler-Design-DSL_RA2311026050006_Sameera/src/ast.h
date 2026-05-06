#ifndef AST_H
#define AST_H

struct ASTNode {
    char* type;
    char* value;
    struct ASTNode* left;
    struct ASTNode* right;
};

struct ASTNode* create_node(char* type, struct ASTNode* left, struct ASTNode* right, char* value);
struct ASTNode* create_leaf(char* value);
struct ASTNode* create_num_leaf(int value);

#endif
