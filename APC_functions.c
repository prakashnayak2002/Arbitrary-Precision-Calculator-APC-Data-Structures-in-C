#include "APC_header.h"

/*
 * Function : print_list
 * ---------------------
 * Prints the number stored in the doubly linked list.
 * If the list is empty, prints 0.
 */
void print_list(Dlist *head)
{
    /* If result list is empty, print zero */
    if (head == NULL)
    {
        printf("0");
        return;
    }

    /* Traverse and print each digit */
    while (head)
    {
        printf("%d", head->data);
        head = head->next;
    }
}

/*
 * Function : string_to_integer
 * ----------------------------
 * Converts a numeric string from command line argument
 * into a doubly linked list (digit by digit).
 * Handles optional '+' or '-' sign.
 */
void string_to_integer(Dlist **head, Dlist **tail, char *argv[], int index)
{
    int i = 0;

    /* Skip sign if present */
    if (argv[index][i] == '-' || argv[index][i] == '+')
    {
        i = 1;
    }

    /* Convert each character digit into list node */
    for (; argv[index][i] != '\0'; i++)
    {
        insert_last(head, tail, argv[index][i] - '0');
    }
}
