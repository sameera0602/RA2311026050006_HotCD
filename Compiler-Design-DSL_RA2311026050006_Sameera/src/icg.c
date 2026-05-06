#include "icg.h"
#include <stdio.h>
#include <string.h>

int temp_count = 0;

char* new_temp() {
    char* temp = malloc(10);
    sprintf(temp, "t%d", temp_count++);
    return temp;
}

char* generate_expr(struct ASTNode* node) {
    if(!node) return "";
    
    if(strcmp(node->type, "id") == 0 || strcmp(node->type, "num") == 0) {
        return node->value;
    }
    
    char* left = generate_expr(node->left);
    char* right = generate_expr(node->right);
    
    char* temp = new_temp();
    
    char op = '?';
    if(strcmp(node->type, "add") == 0) op = '+';
    if(strcmp(node->type, "sub") == 0) op = '-';
    if(strcmp(node->type, "mul") == 0) op = '*';
    if(strcmp(node->type, "div") == 0) op = '/';
    
    printf("%s = %s %c %s\n", temp, left, op, right);
    return temp;
}

void generate_icg(struct ASTNode* node) {
    if(!node) return;
    
    if(strcmp(node->type, "statements") == 0) {
        generate_icg(node->left);
        generate_icg(node->right);
        return;
    }
    
    if(strcmp(node->type, "decl") == 0) {
        // No ICG for declaration
        return;
    }
    
    if(strcmp(node->type, "assign") == 0) {
        char* expr_val = generate_expr(node->right);
        printf("%s = %s\n", node->left->value, expr_val);
        return;
    }
    
    if(strcmp(node->type, "print") == 0) {
        printf("PRINT %s\n", node->left->value);
        return;
    }
    
    generate_icg(node->left);
    generate_icg(node->right);
}
