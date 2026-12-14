# MINILANG Syntax Analyser

## 1. Introduction
The MINILANG Syntax Analyser checks whether source code follows the grammatical rules of the MINILANG programming language.

It receives tokens from the lexical analyser and checks their arrangement using a recursive-descent parsing technique.

## 2. Parsing Technique
MINILANG uses a Recursive-Descent Parser.

Each grammar rule is implemented as a separate C function. The parser reads tokens sequentially and checks whether they follow the expected grammar.

## 3. Main Components

- `parser.h`: Contains the parser function declaration.
- `parser.c`: Contains the recursive-descent parsing functions.
- `main.c`: Provides sample source code and starts syntax analysis.
- `lexer.c`: Supplies tokens to the parser.

## 4. Supported Language Constructs

The current parser supports:

- Variable declarations (`int`, `float`)
- Variable assignments
- Arithmetic expressions
- Relational expressions
- Boolean operators (`&&`, `||`, `!`)
- Print statements
- If and else statements
- While loops
- Code blocks using braces

## 5. Error Handling

The parser reports syntax errors when source code does not follow the defined grammar.

It also detects lexical errors supplied by the lexical analyser.

## 6. Testing

The parser was compiled using GCC and successfully analysed a sample MINILANG program.

Successful output:

Syntax analysis successful!

## 7. Conclusion

The initial MINILANG syntax analyser has been implemented using C and recursive-descent parsing. It works together with the lexical analyser to validate the structure of MINILANG source programs.