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
        "float score = 95.5;\n"
        "if (age >= 18) {\n"
        "    return score;\n"
        "}\n";

    const char *p = source;
    Token token;

    printf("MINILANG LEXICAL ANALYSER\n");
    printf("------------------------\n");

    do {
        token = getNextToken(&p);

        printf("Line: %d | Token: %-10s | Lexeme: %s\n",
               token.line,
               tokenName(token.kind),
               token.text);

    } while (token.kind != T_END &&
             token.kind != T_ERROR);

    return 0;
}
