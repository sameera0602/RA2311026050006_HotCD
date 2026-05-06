#ifndef SEMANTIC_H
#define SEMANTIC_H
#include "ast.h"

void init_symtab();
int semantic_analysis(struct ASTNode* node);

#endif
