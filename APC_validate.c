#include "APC_header.h"

/* Global sign flags for operands */
int sign_flag1 = 1;
int sign_flag2 = 1;

/* Validates command line arguments */
int validation(int argc, char *argv[])
{
    /* Check argument count */
    if (argc != 4)
    {
        printf("\n");
        printf("============================================================\n");
        printf("                    APC - HELP MENU\n");
        printf("============================================================\n");
        printf(" Usage:\n");
        printf("   ./a.out  <operand1>  <operator>  <operand2>\n\n");
        printf(" Operators supported:\n");
        printf("   +   Addition\n");
        printf("   -   Subtraction\n");
        printf("   x   Multiplication\n");
        printf("   /   Division\n");
        printf("============================================================\n\n");
        return FAILURE;
    }

    char *argv1 = argv[1];
    char *argv2 = argv[3];

    /* Detect sign of first operand */
    if (argv[1][0] == '-')
        sign_flag1 = -1;

    /* Detect sign of second operand */
    if (argv[3][0] == '-')
        sign_flag2 = -1;

    /* Check if operand contains only sign */
    if (strlen(argv1) == 1 && (argv1[0] == '+' || argv1[0] == '-'))
    {
        printf("ERROR: First operand contains only sign ('%c')\n", argv1[0]);
        return FAILURE;
    }

    if (strlen(argv2) == 1 && (argv2[0] == '+' || argv2[0] == '-'))
    {
        printf("ERROR: Second operand contains only sign ('%c')\n", argv2[0]);
        return FAILURE;
    }

    /* Operator validation */
    if (strlen(argv[2]) == 1)
    {
        if (!(argv[2][0] == '+' || argv[2][0] == '-' ||argv[2][0] == 'x' || argv[2][0] == '/'))
        {
            printf("ERROR: Invalid operator '%c'\n", argv[2][0]);
            return FAILURE;
        }
    }
    else
    {
        printf("ERROR: Operator must be a single character\n");
        return FAILURE;
    }

    /* Validate first operand digits */
    for (int i = 0; argv1[i] != '\0'; i++)
    {
        if (i == 0 && (argv1[i] == '+' || argv1[i] == '-'))
        continue;

        if (!isdigit(argv1[i]))
        {
            printf("ERROR: First operand contains invalid character '%c'\n",
            argv1[i]);
            return FAILURE;
        }
    }

    /* Validate second operand digits */
    for (int i = 0; argv2[i] != '\0'; i++)
    {
        if (i == 0 && (argv2[i] == '+' || argv2[i] == '-'))
        continue;

        if (!isdigit(argv2[i]))
        {
            printf("ERROR: Second operand contains invalid character '%c'\n",
            argv2[i]);
            return FAILURE;
        }
    }

    return SUCCESS;
}
