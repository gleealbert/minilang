# MINILANG Grammar Specification

**Project:** MINILANG Compiler  
**Group:** Group 1 — T1  
**Course:** CENP4111 — Introduction to Compiler Construction  
**Module:** 3 — Syntax Analysis

## 1. Introduction

The syntax analyser (parser) is the second major phase of the MINILANG compiler.

It receives tokens from the lexical analyser and checks whether they follow the grammatical rules of MINILANG.

MINILANG uses a hand-written recursive-descent LL(1) parser.

## 2. Language Features

The language supports:

- Integer and floating-point variables.
- Variable declarations and assignments.
- Arithmetic expressions.
- Boolean comparisons and logical expressions.
- If/else statements.
- While loops.
- Print statements.
- Code blocks.

## 3. Context-Free Grammar

### Program and statements

```text
PROGRAM       → STATEMENT_LIST

STATEMENT_LIST → STATEMENT STATEMENT_LIST
               | ε

STATEMENT     → DECLARATION
               | ASSIGNMENT
               | PRINT_STATEMENT
               | IF_STATEMENT
               | WHILE_STATEMENT
               | BLOCK
```

### Variable declarations

```text
DECLARATION → TYPE ID = EXPRESSION ;
            | TYPE ID ;

TYPE        → int
            | float
```

### Assignment

```text
ASSIGNMENT → ID = EXPRESSION ;
```

### Print statement

```text
PRINT_STATEMENT → print ( EXPRESSION ) ;
```

### If/else statement

```text
IF_STATEMENT → if ( BOOLEAN_EXPRESSION ) BLOCK ELSE_PART

ELSE_PART    → else BLOCK
             | ε
```

Both branches use blocks enclosed in braces. This avoids the dangling-else ambiguity.

### While statement

```text
WHILE_STATEMENT → while ( BOOLEAN_EXPRESSION ) BLOCK
```

### Blocks

```text
BLOCK → { STATEMENT_LIST }
```

### Boolean expressions

```text
BOOLEAN_EXPRESSION → BOOLEAN_TERM BOOLEAN_TAIL

BOOLEAN_TAIL → || BOOLEAN_TERM BOOLEAN_TAIL
             | ε

BOOLEAN_TERM → BOOLEAN_FACTOR BOOLEAN_TERM_TAIL

BOOLEAN_TERM_TAIL → && BOOLEAN_FACTOR BOOLEAN_TERM_TAIL
                  | ε

BOOLEAN_FACTOR → ! BOOLEAN_FACTOR
               | RELATIONAL_EXPRESSION

RELATIONAL_EXPRESSION → EXPRESSION RELATIONAL_OPERATOR EXPRESSION

RELATIONAL_OPERATOR → <
                     | <=
                     | >
                     | >=
                     | ==
                     | !=
```

### Arithmetic expressions

```text
EXPRESSION → TERM EXPRESSION_TAIL

EXPRESSION_TAIL → + TERM EXPRESSION_TAIL
                | - TERM EXPRESSION_TAIL
                | ε

TERM → FACTOR TERM_TAIL

TERM_TAIL → * FACTOR TERM_TAIL
          | / FACTOR TERM_TAIL
          | ε

FACTOR → ID
       | NUM
       | ( EXPRESSION )
```

## 4. Grammar Design Decisions

1. Left recursion is removed from arithmetic expressions to support recursive-descent parsing.
2. Arithmetic operator precedence is maintained: multiplication and division have higher precedence than addition and subtraction.
3. Logical AND has higher precedence than logical OR.
4. If/else branches require blocks, avoiding dangling-else ambiguity.
5. Empty statement lists are permitted inside blocks.

## 5. Parser Implementation

The parser will use separate functions for:

- `parseProgram()`
- `parseStatement()`
- `parseDeclaration()`
- `parseAssignment()`
- `parsePrintStatement()`
- `parseIfStatement()`
- `parseWhileStatement()`
- `parseBlock()`
- `parseExpression()`
- `parseTerm()`
- `parseFactor()`

The parser will report syntax errors when the received tokens do not follow the grammar.