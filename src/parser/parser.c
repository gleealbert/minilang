#include <stdio.h>
#include <string.h>

#include "parser.h"
#include "../symbol_table/symbol_table.h"
#include "../lexer/lexer.h"

static const char *input;
static Token currentToken;
static int syntaxError;
static char expressionType[10];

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
static int isNumericType(const char *type)
{
    return strcmp(type, "int") == 0 ||
           strcmp(type, "float") == 0;
}

static void mergeExpressionTypes(const char *left,
                                 const char *right)
{
    if (!isNumericType(left) || !isNumericType(right)) {
        error("Invalid arithmetic operation");
        return;
    }

    strcpy(expressionType,
           (strcmp(left, "float") == 0 ||
            strcmp(right, "float") == 0) ? "float" : "int");
}

static int parseFactor(void)
{
    if (currentToken.kind == T_ID) {
        Symbol *symbol = findSymbol(currentToken.text);

        if (symbol == NULL) {
            error("Undeclared variable");
            return 0;
        }

        strcpy(expressionType, symbol->type);
        advance();
        return 1;
    }

    if (currentToken.kind == T_NUM) {
        strcpy(expressionType,
               strpbrk(currentToken.text, ".eE") ? "float" : "int");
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
        char leftType[10];
        strcpy(leftType, expressionType);

        advance();

        if (!parseFactor())
            return 0;

        mergeExpressionTypes(leftType, expressionType);

        if (syntaxError)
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
        char leftType[10];
        strcpy(leftType, expressionType);

        advance();

        if (!parseTerm())
            return 0;

        mergeExpressionTypes(leftType, expressionType);

        if (syntaxError)
            return 0;
    }

    return 1;
}

/* RELATIONAL_EXPRESSION */
static int parseRelationalExpression(void)
{
    if (!parseExpression())
        return 0;

    char leftType[10];
    strcpy(leftType, expressionType);

    if (!(isToken("<") || isToken("<=") ||
          isToken(">") || isToken(">=") ||
          isToken("==") || isToken("!="))) {
        error("Expected relational operator");
        return 0;
    }

    advance();

    if (!parseExpression())
        return 0;

    if (!isNumericType(leftType) ||
        !isNumericType(expressionType)) {
        error("Invalid types in relational expression");
        return 0;
    }

    strcpy(expressionType, "int");
    return 1;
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
    char type[10];
    char name[MAX_NAME_LENGTH];

    strcpy(type, currentToken.text);
    advance();

    if (currentToken.kind != T_ID) {
        error("Expected variable name");
        return 0;
    }

    strcpy(name, currentToken.text);

    if (!addSymbol(name, type)) {
        error("Variable already declared in this scope");
        return 0;
    }

    advance();

    if (isToken("=")) {
        advance();

        if (!parseExpression())
        return 0;

        if (strcmp(type, expressionType) != 0 &&
            strcmp(type, "float") != 0) {
            error("Type mismatch in declaration");
            return 0;
        }
    }

    return expect(";");
}

/* ASSIGNMENT → ID = EXPRESSION ; */
static int parseAssignment(void)
{
    Symbol *symbol = findSymbol(currentToken.text);

if (symbol == NULL) {
    error("Undeclared variable");
    return 0;
}

char variableType[10];
strcpy(variableType, symbol->type);

    advance();

    if (!expect("="))
        return 0;

    if (!parseExpression())
        return 0;
    if (strcmp(variableType, expressionType) != 0 &&
    strcmp(variableType, "float") != 0) {
    error("Type mismatch in assignment");
    return 0;
}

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

    enterScope();

    while (currentToken.kind != T_END &&
           !isToken("}") && !syntaxError) {

        if (!parseStatement()) {
            exitScope();
            return 0;
        }
    }

    if (!expect("}")) {
        exitScope();
        return 0;
    }

    exitScope();
    return 1;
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
    initSymbolTable();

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