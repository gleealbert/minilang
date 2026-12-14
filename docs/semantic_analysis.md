# MINILANG Semantic Analysis

## 1. Introduction
Semantic analysis checks whether a program is meaningful according to the language rules after syntax analysis.

## 2. Implementation
MINILANG performs basic semantic checks using the symbol table and recursive-descent parser.

## 3. Supported Checks
- Detection of undeclared variables.
- Detection of duplicate declarations within the same scope.
- Variable type checking.
- Assignment compatibility checking.
- Arithmetic expression type checking.
- Relational expression type checking.
- Basic scope management.

## 4. Data Types
The current implementation supports:
- Integer (`int`)
- Floating-point (`float`)

An integer value can be assigned to a floating-point variable. A floating-point value cannot be assigned to an integer variable without an explicit conversion.

## 5. Conclusion
The initial semantic analyser has been integrated with the MINILANG parser and symbol table to detect common semantic errors.