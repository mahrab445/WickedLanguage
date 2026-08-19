#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#include "symbol_table.h"

extern int yyparse(void);
extern FILE *yyin;
extern int yylineno;

int main(int argc, char *argv[])
{
    /* Force Windows console to UTF-8 */
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    /* Make stdout/stderr UTF-8 */
    SetEnvironmentVariableA("LANG", "en_US.UTF-8");
    SetEnvironmentVariableA("LC_ALL", "en_US.UTF-8");

    printf("=================================\n");
    printf("        @wicked Language           \n");
    printf("=================================\n");

    if (argc < 2)
    {
        printf("\nUsage: wicked <filename.wkd>\n");
        return 1;
    }

    yyin = fopen(argv[1], "rb");

    if (yyin == NULL)
    {
        printf("\nError: Cannot open file %s\n", argv[1]);
        return 1;
    }

    yylineno = 1;

    if (yyparse() == 0)
    {
        printf("\n---------------------------------\n");
        printf(" Program executed successfully\n");
        printf("---------------------------------\n");

        //print_symbol_table();
    }
    else
    {
        printf("\n---------------------------------\n");
        printf(" Program failed\n");
        printf("---------------------------------\n");
    }

    fclose(yyin);

    return 0;
}