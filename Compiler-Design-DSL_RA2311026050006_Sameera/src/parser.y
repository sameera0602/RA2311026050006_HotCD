%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "semantic.h"
#include "icg.h"

void yyerror(const char *s);
int yylex();

extern FILE *yyin;
struct ASTNode* root;
%}

%union {
    int num;
    char* str;
    struct ASTNode* node;
}

%token <str> IDENTIFIER
%token <num> NUMBER
%token INT PRINT ASSIGN PLUS MINUS MULT DIV SEMI

%type <node> program statement_list statement expression

%left PLUS MINUS
%left MULT DIV

%%
program:
    statement_list { root = $1; }
    ;

statement_list:
    statement { $$ = $1; }
    | statement_list statement { $$ = create_node("statements", $1, $2, NULL); }
    ;

statement:
    INT IDENTIFIER SEMI { $$ = create_node("decl", create_leaf($2), NULL, NULL); }
    | IDENTIFIER ASSIGN expression SEMI { $$ = create_node("assign", create_leaf($1), $3, NULL); }
    | PRINT IDENTIFIER SEMI { $$ = create_node("print", create_leaf($2), NULL, NULL); }
    ;

expression:
    expression PLUS expression { $$ = create_node("add", $1, $3, NULL); }
    | expression MINUS expression { $$ = create_node("sub", $1, $3, NULL); }
    | expression MULT expression { $$ = create_node("mul", $1, $3, NULL); }
    | expression DIV expression { $$ = create_node("div", $1, $3, NULL); }
    | NUMBER { $$ = create_num_leaf($1); }
    | IDENTIFIER { $$ = create_leaf($1); }
    ;
%%

void yyerror(const char *s) {
    fprintf(stderr, "Error: %s\n", s);
}

int main(int argc, char **argv) {
    if (argc > 1) {
        yyin = fopen(argv[1], "r");
        if (!yyin) {
            perror("fopen");
            return 1;
        }
    }
    
    printf("--- Compiling --- \n");
    yyparse();
    
    printf("1. AST Constructed successfully.\n");
    
    init_symtab();
    if(semantic_analysis(root)) {
        printf("2. Semantic Analysis passed.\n");
        printf("3. Generating Intermediate Code:\n\n");
        generate_icg(root);
    } else {
        printf("Semantic Error found!\n");
    }

    return 0;
}
