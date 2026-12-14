
#include "lexer.h"

#include <ctype.h>
#include <string.h>

/* Current source-code line */
static int currentLine = 1;

/* Reset lexer before scanning a new source file */
void resetLexer(void)
{
    currentLine = 1;
}
/* Store token information */
static void setToken(Token *token, Kind kind,
                     const char *start, int length, int line)
{
    token->kind = kind;
    token->line = line;

    if (length >= MAX_LEXEME_LENGTH) {
        token->kind = T_ERROR;
        length = MAX_LEXEME_LENGTH - 1;
    }

    memcpy(token->text, start, length);
    token->text[length] = '\0';
}

/* Check reserved keywords */
static int isKeyword(const char *word)
{
    const char *keywords[] = {
        "int", "float", "if", "else",
    "while", "print", "return"
    };

    int count = sizeof(keywords) / sizeof(keywords[0]);

    for (int i = 0; i < count; i++) {
        if (strcmp(word, keywords[i]) == 0)
            return 1;
    }

    return 0;
}

/* Get the next token */
Token getNextToken(const char **p)
{
    Token token;
    const char *start;
    int line;

    /* Skip whitespace and comments */
    while (**p != '\0') {

        if (isspace((unsigned char)**p)) {
            if (**p == '\n')
                currentLine++;

            (*p)++;
            continue;
        }

        /* Single-line comment */
        if ((*p)[0] == '/' && (*p)[1] == '/') {
            while (**p != '\0' && **p != '\n')
                (*p)++;

            continue;
        }

        /* Multi-line comment */
        if ((*p)[0] == '/' && (*p)[1] == '*') {
            line = currentLine;
            (*p) += 2;

            while (**p != '\0' &&
                   !((*p)[0] == '*' && (*p)[1] == '/')) {

                if (**p == '\n')
                    currentLine++;

                (*p)++;
            }

            if (**p == '\0') {
                setToken(&token, T_ERROR,
                         "Unclosed comment", 16, line);
                return token;
            }

            (*p) += 2;
            continue;
        }

        break;
    }

    line = currentLine;
    start = *p;

    /* End of input */
    if (**p == '\0') {
        setToken(&token, T_END, "", 0, line);
        return token;
    }

    /* Identifier or keyword */
    if (isalpha((unsigned char)**p) || **p == '_') {

        while (isalnum((unsigned char)**p) || **p == '_')
            (*p)++;

        setToken(&token, T_ID, start,
                 (int)(*p - start), line);

        if (token.kind != T_ERROR && isKeyword(token.text))
            token.kind = T_KEYWORD;

        return token;
    }

    /* Integer or real number */
    if (isdigit((unsigned char)**p)) {

        while (isdigit((unsigned char)**p))
            (*p)++;

        /* Decimal part */
        if (**p == '.' && isdigit((unsigned char)(*p)[1])) {
            (*p)++;

            while (isdigit((unsigned char)**p))
                (*p)++;
        }

        /* Exponent part */
        if (**p == 'E' || **p == 'e') {
            (*p)++;

            if (**p == '+' || **p == '-')
                (*p)++;

            if (!isdigit((unsigned char)**p)) {
                setToken(&token, T_ERROR, start,
                         (int)(*p - start), line);
                return token;
            }

            while (isdigit((unsigned char)**p))
                (*p)++;
        }

        setToken(&token, T_NUM, start,
                 (int)(*p - start), line);

        return token;
    }

    /* Two-character operators */
    if (((*p)[0] == '<' && (*p)[1] == '=') ||
    ((*p)[0] == '>' && (*p)[1] == '=') ||
    ((*p)[0] == '=' && (*p)[1] == '=') ||
    ((*p)[0] == '!' && (*p)[1] == '=') ||
    ((*p)[0] == '&' && (*p)[1] == '&') ||
    ((*p)[0] == '|' && (*p)[1] == '|')) {

        (*p) += 2;
        setToken(&token, T_OP, start, 2, line);
        return token;
    }

    /* Single-character operators */
    if (strchr("+-*/=<>", **p) != NULL) {

        (*p)++;

        setToken(&token, T_OP, start, 1, line);
        return token;
    }

    /* Separators */
    if (strchr(";,(){}", **p) != NULL) {

        (*p)++;

        setToken(&token, T_SEP, start, 1, line);
        return token;
    }

    /* Unknown character */
    (*p)++;

    setToken(&token, T_ERROR, start, 1, line);
    return token;
}