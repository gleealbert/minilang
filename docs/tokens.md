
# MINILANG Token Specification

**Project:** MINILANG Compiler  
**Group:** Group 1 — T1  
**Course:** CENP4111 — Introduction to Compiler Construction  
**Module:** 2 — Lexical Analysis

## 1. Introduction

The lexical analyser (scanner) is the first phase of the compiler. It reads the source code as a stream of characters, groups characters into lexemes, and returns tokens to the parser.

A token is a category of lexical unit, a lexeme is the actual text matched in the source code, and a pattern is the rule defining the token.

## 2. Token Categories

The initial scanner uses the following token kinds from Lesson 2.1.

| Token Kind | Description | Examples |
|---|---|---|
| T_ID | Identifier | value, count, student |
| T_NUM | Numeric constant | 10, 100, 250 |
| T_KEYWORD | Reserved keyword | int, float, if, else, return |
| T_OP | Operator | +, -, *, /, =, <, > |
| T_SEP | Separator | ;, ,, (, ), {, } |
| T_END | End of input | End of source code |
| T_ERROR | Invalid token | @, # |

## 3. Reserved Keywords

The initial keyword table provided in Lesson 2.1 contains:

| Keyword |
|---|
| int |
| float |
| if |
| else |
| return |

Keywords must be recognised before identifiers when both patterns match the same lexeme.

## 4. Regular Definitions

The following regular definitions are taken from Lesson 2.1.

| Name | Regular Definition |
|---|---|
| letter | A-Z \| a-z |
| digit | 0-9 |
| id | letter (letter \| digit)* |
| integer | digit+ |
| sign | + \| - |
| real | digit+ . digit+ ((E \| e) sign? digit+)? |
| relop | < \| <= \| = \| != \| > \| >= |

**Note:** The C scanner example in Lesson 2.1 also allows underscores in identifiers.

## 5. Operators

### 5.1 Arithmetic Operators

| Operator | Lexeme |
|---|---|
| Addition | + |
| Subtraction | - |
| Multiplication | * |
| Division | / |

### 5.2 Relational Operators

| Operator | Lexeme |
|---|---|
| Less than | < |
| Less than or equal | <= |
| Equal | = |
| Not equal | != |
| Greater than | > |
| Greater than or equal | >= |

### 5.3 Additional Operators

The guided lab requires extending the scanner to recognise:

| Operator | Lexeme |
|---|---|
| Equality comparison | == |

This is an extension to be confirmed in the final language specification.

## 6. Separators

| Separator | Lexeme |
|---|---|
| Semicolon | ; |
| Comma | , |
| Left parenthesis | ( |
| Right parenthesis | ) |
| Left brace | { |
| Right brace | } |

## 7. Whitespace and Comments

The scanner must:

- Ignore spaces and tabs.
- Ignore newline characters while tracking line numbers.
- Skip `//` line comments.
- Skip `/* ... */` block comments.
- Report an error if a block comment is not closed.

## 8. Scanning Rules

The scanner must follow these rules:

1. **Longest match:** Read the longest sequence of characters that forms a valid token.
2. **Reserved-word priority:** Recognise keywords before identifiers.
3. **Whitespace handling:** Ignore whitespace between tokens.
4. **Comment handling:** Skip comments instead of returning them as tokens.
5. **Lexical error handling:** Report characters that cannot form valid tokens.
6. **On-demand scanning:** Return one token whenever the parser calls `getNextToken()`.

## 9. Example of Tokenisation

Source code:

```c
int value = 100;
```

Expected token stream:

| Lexeme | Token Kind |
|---|---|
| int | T_KEYWORD |
| value | T_ID |
| = | T_OP |
| 100 | T_NUM |
| ; | T_SEP |
| End of input | T_END |

## 10. Longest Match Example

Input:

```c
intvalue
```

Expected result:

| Lexeme | Token Kind |
|---|---|
| intvalue | T_ID |

The scanner must not split `intvalue` into `int` and `value`.

## 11. Scanner Implementation

The scanner will be implemented in C using a hand-written scanning function:

```c
Token getNextToken(const char **p);
```

The token structure follows the Lesson 2.1 example:

```c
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
    char text[64];
} Token;
```

## 12. Testing Requirements

The scanner will be tested using:

- Valid identifiers.
- Integer constants.
- Keywords.
- Arithmetic and relational operators.
- Separators.
- Whitespace and comments.
- Invalid characters.
- Two-character operators.
- Real numbers.

The scanner must produce the correct token kind and lexeme for each test.
