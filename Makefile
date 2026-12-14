CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = minilang

SOURCES = src/main.c src/lexer/lexer.c

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe

.PHONY: all run clean
