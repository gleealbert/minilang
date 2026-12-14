#include <stdio.h>
#include "lexer/lexer.h"

/* Convert token kinds into readable names */
const char *tokenName(Kind kind)
{
    switch (kind) {
        case T_ID:      return "T_ID";
        case T_NUM:     return "T_NUM";
        case T_KEYWORD: return "T_KEYWORD";
        case T_OP:      return "T_OP";
        case T_SEP:     return "T_SEP";
        case T_END:     return "T_END";
        case T_ERROR:   return "T_ERROR";
        default:        return "UNKNOWN";
    }
}

int main(void)
{
    const char *source =

     "int age = 20;\n"
    "float price = 12.5E+3;\n"
    "float amount = 2e-4;\n"
    "if (age >= 18 && age != 0) {\n"
    "    age = age + 1;\n"
    "}\n"
    "a ! b\n";

    const char *p = source;
    Token token;

    printf("MINILANG LEXICAL ANALYSER\n");
    printf("------------------------\n");
    resetLexer();
    do {
        token = getNextToken(&p);

        printf("Line: %d | Token: %-10s | Lexeme: %s\n",
                    token.line,
                    tokenName(token.kind),
                    token.text);

    }  while (token.kind != T_END);

    return 0;
}
