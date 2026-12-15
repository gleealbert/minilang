
CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = minilang
SOURCES = src/main.c

AST_TEST = ast_test
AST_SOURCES = tests/ast/test_ast.c src/ast/ast.c

.PHONY: all run test clean

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

$(AST_TEST): $(AST_SOURCES) src/ast/ast.h
	$(CC) $(CFLAGS) -Isrc/ast $(AST_SOURCES) -o $(AST_TEST)

test: $(AST_TEST)
	./$(AST_TEST)

clean:
	rm -f $(TARGET) $(AST_TEST) $(TARGET).exe
