# Compiler Design DSL - Nova

## Project Description
Nova is a custom Domain-Specific Language (DSL) compiler built as part of the Compiler Design coursework. The compiler demonstrates a full front-end compilation pipeline, translating a high-level custom syntax into Three-Address Code (TAC).

## Architecture & Modules
- **Lexical Analysis:** Implemented using Flex (`src/lexer.l`)
- **Syntax Analysis & AST:** Implemented using Bison and C (`src/parser.y`, `src/ast.c`)
- **Semantic Analysis:** Symbol table generation and scope checking (`src/semantic.c`)
- **Intermediate Code Generation:** Three Address Code generation (`src/icg.c`)

## Tools Used
- `flex` (Lexical Analyzer Generator)
- `bison` / `yacc` (Parser Generator)
- `gcc` (C Compiler)

## Steps to Run
1. Generate the Lexer and Parser C code:
   ```bash
   flex src/lexer.l
   bison -d src/parser.y
   ```
2. Compile the source code:
   ```bash
   gcc lex.yy.c parser.tab.c src/ast.c src/semantic.c src/icg.c -o nova_compiler
   ```
3. Run the compiler against the sample input:
   ```bash
   ./nova_compiler test/input.nova
   ```

## Sample Input/Output
See `test/input.nova` for the code, and `Execution_Screenshot.png` for the compilation results.

## Team Details
- **Name:** Sameera
- **Reg No:** RA2311026050006
