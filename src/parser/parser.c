#include <stdio.h>
#include <string.h>

#include "parser.h"
#include "../lexer/lexer.h"

static const char *input;
static Token currentToken;
static int syntaxError;

/* Move to the next token */
static void advance(void)
{
    currentToken = getNextToken(&input);

    if (currentToken.kind == T_ERROR) {
        printf("Lexical error on line %d: %s\n",
               currentToken.line, currentToken.text);
        syntaxError = 1;
    }
}

/* Check token text */
static int isToken(const char *text)
{
    return strcmp(currentToken.text, text) == 0;
}

/* Display syntax errors */
static void error(const char *message)
{
    if (!syntaxError) {
        printf("Syntax error on line %d: %s\n",
               currentToken.line, message);
    }

    syntaxError = 1;
}

/* Expect a particular token */
static int expect(const char *text)
{
    if (isToken(text)) {
        advance();
        return 1;
    }

    error("Unexpected token");
    return 0;
}

static int parseExpression(void);
static int parseStatement(void);
static int parseBlock(void);
static int parseBooleanExpression(void);

/* FACTOR → ID | NUM | ( EXPRESSION ) */
static int parseFactor(void)
{
    if (currentToken.kind == T_ID ||
        currentToken.kind == T_NUM) {
        advance();
        return 1;
    }

    if (isToken("(")) {
        advance();

        if (!parseExpression())
            return 0;

        return expect(")");
    }

    error("Expected identifier, number or expression");
    return 0;
}

/* TERM → FACTOR ((* | /) FACTOR)* */
static int parseTerm(void)
{
    if (!parseFactor())
        return 0;

    while (isToken("*") || isToken("/")) {
        advance();

        if (!parseFactor())
            return 0;
    }

    return 1;
}

/* EXPRESSION → TERM ((+ | -) TERM)* */
static int parseExpression(void)
{
    if (!parseTerm())
        return 0;

    while (isToken("+") || isToken("-")) {
        advance();

        if (!parseTerm())
            return 0;
    }

    return 1;
}

/* RELATIONAL_EXPRESSION */
static int parseRelationalExpression(void)
{
    if (!parseExpression())
        return 0;

    if (!(isToken("<") || isToken("<=") ||
          isToken(">") || isToken(">=") ||
          isToken("==") || isToken("!="))) {
        error("Expected relational operator");
        return 0;
    }

    advance();

    return parseExpression();
}

/* BOOLEAN_FACTOR → ! BOOLEAN_FACTOR | RELATIONAL_EXPRESSION */
static int parseBooleanFactor(void)
{
    if (isToken("!")) {
        advance();
        return parseBooleanFactor();
    }

    return parseRelationalExpression();
}

/* BOOLEAN_TERM → BOOLEAN_FACTOR (&& BOOLEAN_FACTOR)* */
static int parseBooleanTerm(void)
{
    if (!parseBooleanFactor())
        return 0;

    while (isToken("&&")) {
        advance();

        if (!parseBooleanFactor())
            return 0;
    }

    return 1;
}

/* BOOLEAN_EXPRESSION → BOOLEAN_TERM (|| BOOLEAN_TERM)* */
static int parseBooleanExpression(void)
{
    if (!parseBooleanTerm())
        return 0;

    while (isToken("||")) {
        advance();

        if (!parseBooleanTerm())
            return 0;
    }

    return 1;
}

/* DECLARATION → TYPE ID [= EXPRESSION] ; */
static int parseDeclaration(void)
{
    advance(); /* int or float */

    if (currentToken.kind != T_ID) {
        error("Expected variable name");
        return 0;
    }

    advance();

    if (isToken("=")) {
        advance();

        if (!parseExpression())
            return 0;
    }

    return expect(";");
}

/* ASSIGNMENT → ID = EXPRESSION ; */
static int parseAssignment(void)
{
    advance(); /* Identifier */

    if (!expect("="))
        return 0;

    if (!parseExpression())
        return 0;

    return expect(";");
}

/* PRINT_STATEMENT → print ( EXPRESSION ) ; */
static int parsePrintStatement(void)
{
    advance(); /* print */

    if (!expect("("))
        return 0;

    if (!parseExpression())
        return 0;

    if (!expect(")"))
        return 0;

    return expect(";");
}

/* BLOCK → { STATEMENT_LIST } */
static int parseBlock(void)
{
    if (!expect("{"))
        return 0;

    while (currentToken.kind != T_END &&
           !isToken("}") && !syntaxError) {

        if (!parseStatement())
            return 0;
    }

    return expect("}");
}

/* IF_STATEMENT → if ( BOOLEAN_EXPRESSION ) BLOCK [else BLOCK] */
static int parseIfStatement(void)
{
    advance(); /* if */

    if (!expect("("))
        return 0;

    if (!parseBooleanExpression())
        return 0;

    if (!expect(")"))
        return 0;

    if (!parseBlock())
        return 0;

    if (isToken("else")) {
        advance();

        if (!parseBlock())
            return 0;
    }

    return 1;
}

/* WHILE_STATEMENT */
static int parseWhileStatement(void)
{
    advance(); /* while */

    if (!expect("("))
        return 0;

    if (!parseBooleanExpression())
        return 0;

    if (!expect(")"))
        return 0;

    return parseBlock();
}

/* STATEMENT */
static int parseStatement(void)
{
    if (currentToken.kind == T_KEYWORD) {

        if (isToken("int") || isToken("float"))
            return parseDeclaration();

        if (isToken("print"))
            return parsePrintStatement();

        if (isToken("if"))
            return parseIfStatement();

        if (isToken("while"))
            return parseWhileStatement();
    }

    if (currentToken.kind == T_ID)
        return parseAssignment();

    if (isToken("{"))
        return parseBlock();

    error("Invalid statement");
    return 0;
}

/* PROGRAM → STATEMENT_LIST */
static int parseProgram(void)
{
    while (currentToken.kind != T_END && !syntaxError) {
        if (!parseStatement())
            return 0;
    }

    return !syntaxError;
}

/* Public parser function */
int parseSource(const char *source)
{
    input = source;
    syntaxError = 0;

    resetLexer();
    advance();

    if (syntaxError)
        return 0;

    if (parseProgram()) {
        printf("Syntax analysis successful!\n");
        return 1;
    }

    printf("Syntax analysis failed.\n");
    return 0;
}