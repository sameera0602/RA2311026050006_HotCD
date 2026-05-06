#include "semantic.h"
#include <stdio.h>
#include <string.h>

char symtab[100][50];
int sym_count = 0;

void init_symtab() {
    sym_count = 0;
}

int is_declared(char* name) {
    for(int i=0; i<sym_count; i++) {
        if(strcmp(symtab[i], name) == 0) return 1;
    }
    return 0;
}

void declare_var(char* name) {
    if(!is_declared(name)) {
        strcpy(symtab[sym_count++], name);
    }
}

int semantic_analysis(struct ASTNode* node) {
    if(!node) return 1;
    
    if(strcmp(node->type, "decl") == 0) {
        declare_var(node->left->value);
        return 1;
    }
    
    if(strcmp(node->type, "assign") == 0) {
        if(!is_declared(node->left->value)) {
            printf("Semantic Error: Variable '%s' undeclared before assignment.\n", node->left->value);
            return 0;
        }
    }
    
    if(strcmp(node->type, "id") == 0) {
        if(!is_declared(node->value)) {
            printf("Semantic Error: Variable '%s' undeclared.\n", node->value);
            return 0;
        }
    }
    
    int left_ok = semantic_analysis(node->left);
    int right_ok = semantic_analysis(node->right);
    
    return left_ok && right_ok;
}
