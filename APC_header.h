#ifndef APC_HEADER
#define APC_HEADER

#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

/* Status macros */
#define SUCCESS  1
#define FAILURE  0

/* Doubly linked list node */
typedef struct node
{
    int data;
    struct node *next;
    struct node *prev;
} Dlist;

/* Input validation */
int validation(int argc, char *argv[]);

/* Convert string operand to linked list */
void string_to_integer(Dlist **head, Dlist **tail, char *argv[], int index);

/* Arithmetic operation prototypes */
int apc_addition(Dlist *head1, Dlist *tail1,Dlist *head2, Dlist *tail2,Dlist **res_head, Dlist **res_tail);

int apc_substraction(Dlist *head1, Dlist *tail1,Dlist *head2, Dlist *tail2,Dlist **res_head, Dlist **res_tail);

int apc_multiplication(Dlist *head1, Dlist *tail1,Dlist *head2, Dlist *tail2,Dlist **res_head, Dlist **res_tail);

int apc_division(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **headR, Dlist **tailR);

/* Helper functions */
int insert_first_for_remaining_node(Dlist *tail2,Dlist **res_head, Dlist **res_tail);

int insert_first_for_sub(Dlist *tail1, Dlist *tail2,Dlist **res_head, Dlist **res_tail);

int insert_first_for_remaining_node1(Dlist *tail2,Dlist **res_head, Dlist **res_tail);

void adding_zeros(Dlist **mtail1);

void is_carry(int *carry, Dlist **mhead1);

int multi_sub_function(Dlist *tail1, int *carry, int data,Dlist **mhead1, Dlist **mtail1);

/* List operations */
int insert_last(Dlist **head, Dlist **tail, int data);

int is_grater(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2);

int delete_first(Dlist **head, Dlist **tail);

int delete_list(Dlist **head, Dlist **tail);

void remove_trailing_zeros(Dlist **head, Dlist **tail);

int get_element(Dlist **ptr);

/* Output */
void print_list(Dlist *head);

#endif
