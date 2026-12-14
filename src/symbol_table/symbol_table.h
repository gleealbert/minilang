#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#define MAX_SYMBOLS 100
#define MAX_NAME_LENGTH 64

typedef struct {
    char name[MAX_NAME_LENGTH];
    char type[10];
    int scope;
} Symbol;

void initSymbolTable(void);
int addSymbol(const char *name, const char *type);
Symbol *findSymbol(const char *name);
void enterScope(void);
void exitScope(void);
void displaySymbolTable(void);

#endif