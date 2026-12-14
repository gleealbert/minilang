
#ifndef LEXER_H
#define LEXER_H

#define MAX_LEXEME_LENGTH 64

typedef enum {
    T_ID,
    T_NUM,
    T_KEYWORD,
    T_OP,
    T_SEP,
    T_END,
    T_ERROR
} Kind;

typedef struct {
    Kind kind;
    char text[MAX_LEXEME_LENGTH];
    int line;
} Token;

Token getNextToken(const char **p);

void resetLexer(void);

#endif
