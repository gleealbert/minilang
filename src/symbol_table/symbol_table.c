#include <stdio.h>
#include <string.h>

#include "symbol_table.h"

static Symbol symbols[MAX_SYMBOLS];
static int symbolCount = 0;
static int currentScope = 0;

void initSymbolTable(void)
{
    symbolCount = 0;
    currentScope = 0;
}

int addSymbol(const char *name, const char *type)
{
    for (int i = 0; i < symbolCount; i++) {
        if (symbols[i].scope == currentScope &&
            strcmp(symbols[i].name, name) == 0) {
            return 0;
        }
    }

    if (symbolCount >= MAX_SYMBOLS)
        return 0;

    strcpy(symbols[symbolCount].name, name);
    strcpy(symbols[symbolCount].type, type);
    symbols[symbolCount].scope = currentScope;

    symbolCount++;
    return 1;
}

Symbol *findSymbol(const char *name)
{
    for (int i = symbolCount - 1; i >= 0; i--) {
        if (strcmp(symbols[i].name, name) == 0)
            return &symbols[i];
    }

    return NULL;
}

void enterScope(void)
{
    currentScope++;
}

void exitScope(void)
{
    if (currentScope > 0) {
        while (symbolCount > 0 &&
               symbols[symbolCount - 1].scope == currentScope) {
            symbolCount--;
        }

        currentScope--;
    }
}

void displaySymbolTable(void)
{
    printf("\nSYMBOL TABLE\n");
    printf("--------------------------------\n");
    printf("%-15s %-10s %-10s\n", "Name", "Type", "Scope");

    for (int i = 0; i < symbolCount; i++) {
        printf("%-15s %-10s %-10d\n",
               symbols[i].name,
               symbols[i].type,
               symbols[i].scope);
    }
}