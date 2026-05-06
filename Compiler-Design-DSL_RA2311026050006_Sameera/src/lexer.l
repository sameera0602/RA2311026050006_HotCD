%{
#include "parser.tab.h"
#include <stdio.h>
#include <stdlib.h>

void yyerror(const char *s);
%}

%%
[ \t\n]       { /* Ignore whitespace */ }
"int"         { return INT; }
"print"       { return PRINT; }
[a-zA-Z_][a-zA-Z0-9_]* { yylval.str = strdup(yytext); return IDENTIFIER; }
[0-9]+        { yylval.num = atoi(yytext); return NUMBER; }
"="           { return ASSIGN; }
"+"           { return PLUS; }
"-"           { return MINUS; }
"*"           { return MULT; }
"/"           { return DIV; }
";"           { return SEMI; }
.             { yyerror("Unknown character"); }
%%

int yywrap() {
    return 1;
}
