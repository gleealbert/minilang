#include <stdio.h>
#include "parser/parser.h"

int main(void)
{
    const char *source =
        "int age = 20;\n"
        "float price = 12.5;\n"
        "age = age + 1;\n"
        "print(age);\n"
        "if (age >= 18) {\n"
        "    print(age);\n"
        "} else {\n"
        "    print(0);\n"
        "}\n"
        "while (age < 25) {\n"
        "    age = age + 1;\n"
        "}\n";

    printf("MINILANG SYNTAX ANALYSER\n");
    printf("-----------------------\n");

    parseSource(source);

    return 0;
}