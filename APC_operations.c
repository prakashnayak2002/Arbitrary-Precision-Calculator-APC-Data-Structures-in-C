#include "APC_header.h"

/* --------------------------------------------------
   Global variables used for arithmetic operations
-------------------------------------------------- */
int carry;     // Stores carry during addition and multiplication
int borrow;    // Stores borrow during subtraction

/* ================= ADDITION ================= */

/*
 * Function : apc_addition
 * Purpose  : Adds two big numbers represented as doubly linked lists
 * Approach : Digit-by-digit addition from LSB to MSB using carry
 */
int apc_addition(Dlist *head1, Dlist *tail1,Dlist *head2, Dlist *tail2,Dlist **res_head, Dlist **res_tail)
{
    carry = 0;  // Reset carry before starting addition

    /* Add digits starting from Least Significant Digit */
    while (tail1 && tail2)
    {
        int sum = tail1->data + tail2->data + carry;
        carry = sum / 10;   // Extract carry

        /* Create node for current result digit */
        Dlist *new = malloc(sizeof(Dlist));
        if (!new) return FAILURE;

        new->data = sum % 10;  // Store unit digit
        new->prev = NULL;
        new->next = *res_head;

        /* Insert at front to maintain MSB → LSB order */
        if (*res_head)
            (*res_head)->prev = new;
        else
            *res_tail = new;

        *res_head = new;

        /* Move to next higher digit */
        tail1 = tail1->prev;
        tail2 = tail2->prev;
    }

    /* Process remaining digits if any number is longer */
    if (tail1)
        insert_first_for_remaining_node(tail1, res_head, res_tail);
    if (tail2)
        insert_first_for_remaining_node(tail2, res_head, res_tail);

    /* Insert remaining carry if present */
    if (carry)
    {
        Dlist *new = malloc(sizeof(Dlist));
        new->data = carry;
        new->prev = NULL;
        new->next = *res_head;
        (*res_head)->prev = new;
        *res_head = new;
    }

    return SUCCESS;
}

/*
 * Function : insert_first_for_remaining_node
 * Purpose  : Handles remaining digits after addition
 * Logic    : Adds carry to leftover digits and inserts at front
 */
int insert_first_for_remaining_node(Dlist *tail,Dlist **res_head,Dlist **res_tail)
{
    while (tail)
    {
        int val = tail->data + carry;
        carry = (val >= 10);   // Update carry
        val %= 10;             // Keep digit in range

        Dlist *new = malloc(sizeof(Dlist));
        if (!new) return FAILURE;

        new->data = val;
        new->prev = NULL;
        new->next = *res_head;

        if (*res_head)
            (*res_head)->prev = new;
        else
            *res_tail = new;

        *res_head = new;
        tail = tail->prev;
    }
    return SUCCESS;
}

/* ================= SUBTRACTION ================= */

/*
 * Function : apc_substraction
 * Purpose  : Subtracts two big numbers using linked lists
 * Approach : Determines larger number, then subtracts digit by digit
 */
int apc_substraction(Dlist *head1, Dlist *tail1,Dlist *head2, Dlist *tail2,Dlist **res_head, Dlist **res_tail)
{
    borrow = 0;   // Reset borrow before subtraction

    Dlist *temp1 = head1;
    Dlist *temp2 = head2;
    int count1 = 0, count2 = 0;

    /* Count number of digits in both numbers */
    while (temp1) { temp1 = temp1->next; count1++; }
    while (temp2) { temp2 = temp2->next; count2++; }

    /* Choose larger number as minuend */
    if (count2 < count1)
        return insert_first_for_sub(tail1, tail2, res_head, res_tail);

    if (count1 < count2)
        return insert_first_for_sub(tail2, tail1, res_head, res_tail);

    /* If equal length, compare digit by digit */
    temp1 = head1;
    temp2 = head2;

    while (temp1)
    {
        if (temp1->data < temp2->data)
            return insert_first_for_sub(tail2, tail1, res_head, res_tail);

        if (temp1->data > temp2->data)
            return insert_first_for_sub(tail1, tail2, res_head, res_tail);

        temp1 = temp1->next;
        temp2 = temp2->next;
    }

    return insert_first_for_sub(tail1, tail2, res_head, res_tail);
}

/*
 * Function : insert_first_for_sub
 * Purpose  : Core subtraction logic with borrow handling
 */
int insert_first_for_sub(Dlist *tail1, Dlist *tail2,Dlist **res_head, Dlist **res_tail)
{
    while (tail1 && tail2)
    {
        int d1 = tail1->data - borrow;
        int d2 = tail2->data;

        /* Borrow handling */
        if (d1 < d2)
        {
            d1 += 10;
            borrow = 1;
        }
        else
            borrow = 0;

        Dlist *new = malloc(sizeof(Dlist));
        if (!new) return FAILURE;

        new->data = d1 - d2;
        new->prev = NULL;
        new->next = *res_head;

        if (*res_head)
            (*res_head)->prev = new;
        else
            *res_tail = new;

        *res_head = new;

        tail1 = tail1->prev;
        tail2 = tail2->prev;
    }

    /* Handle remaining digits of larger number */
    if (tail1)
        return insert_first_for_remaining_node1(tail1, res_head, res_tail);

    return SUCCESS;
}

/*
 * Function : insert_first_for_remaining_node1
 * Purpose  : Handles leftover digits after subtraction
 */
int insert_first_for_remaining_node1(Dlist *tail,Dlist **res_head,Dlist **res_tail)
{
    while (tail)
    {
        int val = tail->data - borrow;

        if (val < 0)
        {
            val += 10;
            borrow = 1;
        }
        else
            borrow = 0;

        Dlist *new = malloc(sizeof(Dlist));
        if (!new) return FAILURE;

        new->data = val;
        new->prev = NULL;
        new->next = *res_head;

        if (*res_head)
            (*res_head)->prev = new;
        else
            *res_tail = new;

        *res_head = new;
        tail = tail->prev;
    }
    return SUCCESS;
}

/* ================= MULTIPLICATION ================= */

static int count = 0;  // Keeps track of decimal shift

/*
 * Function : apc_multiplication
 * Purpose  : Multiplies two big numbers using long multiplication
 */
int apc_multiplication(Dlist *head1, Dlist *tail1,Dlist *head2, Dlist *tail2,Dlist **res_head, Dlist **res_tail)
{
    count = 0;
    *res_head = *res_tail = NULL;

    while (tail2)
    {
        int carry = 0;
        Dlist *mhead = NULL, *mtail = NULL;

        /* Multiply first number with single digit */
        multi_sub_function(tail1, &carry, tail2->data, &mhead, &mtail);
        is_carry(&carry, &mhead);

        /* Shift partial product */
        for (int i = 0; i < count; i++)
            adding_zeros(&mtail);

        /* Add partial product to final result */
        if (!*res_head)
            *res_head = mhead, *res_tail = mtail;
        else
        {
            Dlist *th = NULL, *tt = NULL;
            apc_addition(*res_head, *res_tail, mhead, mtail, &th, &tt);

            delete_list(res_head, res_tail);
            delete_list(&mhead, &mtail);

            *res_head = th;
            *res_tail = tt;
        }

        count++;
        tail2 = tail2->prev;
    }
    return SUCCESS;
}

/*
 * Function : multi_sub_function
 * Purpose  : Multiplies linked list number with single digit
 */
int multi_sub_function(Dlist *tail, int *carry, int digit,Dlist **mhead, Dlist **mtail)
{
    while (tail)
    {
        int product = tail->data * digit + *carry;
        *carry = product / 10;

        Dlist *new = malloc(sizeof(Dlist));
        new->data = product % 10;
        new->prev = NULL;
        new->next = *mhead;

        if (*mhead)
            (*mhead)->prev = new;
        else
            *mtail = new;

        *mhead = new;
        tail = tail->prev;
    }
    return SUCCESS;
}

/*
 * Function : is_carry
 * Purpose  : Adds leftover carry after multiplication
 */
void is_carry(int *carry, Dlist **mhead)
{
    if (*carry)
    {
        Dlist *new = malloc(sizeof(Dlist));
        new->data = *carry;
        new->prev = NULL;
        new->next = *mhead;
        (*mhead)->prev = new;
        *mhead = new;
        *carry = 0;
    }
}

/*
 * Function : adding_zeros
 * Purpose  : Appends zero to shift number left
 */
void adding_zeros(Dlist **mtail)
{
    Dlist *new = malloc(sizeof(Dlist));
    new->data = 0;
    new->next = NULL;
    new->prev = *mtail;
    (*mtail)->next = new;
    *mtail = new;
}

/* ================= DIVISION ================= */

/*
 * Function : apc_division
 * Purpose  : Performs floor division using long division method
 */
int apc_division(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **headR, Dlist **tailR)
{
    if (*head2 == NULL)
    {
        printf("We can not divide number with ZERO\n");
        return FAILURE;
    }

    int count = 0;
    Dlist *temp = *head1;
    Dlist *t_head = NULL, *t_tail = NULL;
    Dlist *rem_head = NULL, *rem_tail = NULL;

    while (temp)
    {
        /* Bring down next digit */
        insert_last(&t_head, &t_tail, temp->data);
        remove_trailing_zeros(&t_head, &t_tail);

        /* Repeated subtraction */
        while (is_grater(&t_head, &t_tail, head2, tail2) == 1)
        {
            apc_substraction(t_head, t_tail, *head2, *tail2,&rem_head, &rem_tail);
            count++;

            delete_list(&t_head, &t_tail);
            t_head = rem_head;
            t_tail = rem_tail;
            rem_head = rem_tail = NULL;

            remove_trailing_zeros(&t_head, &t_tail);
        }

        /* Store quotient digit */
        insert_last(headR, tailR, count);
        count = 0;
        temp = temp->next;
    }
    return SUCCESS;
}

/* ================= UTILITY FUNCTIONS ================= */

/*
 * Returns data of a node
 */
int get_element(Dlist **ptr)
{
    if (*ptr == NULL) return FAILURE;
    return (*ptr)->data;
}

/*
 * Removes leading zeros from number
 */
void remove_trailing_zeros(Dlist **head, Dlist **tail)
{
    while (*head && (*head)->data == 0)
        delete_first(head, tail);
}

/*
 * Deletes first node of list
 */
int delete_first(Dlist **head, Dlist **tail)
{
    if (*head == NULL) return FAILURE;

    if (*head == *tail)
    {
        free(*tail);
        *head = *tail = NULL;
        return SUCCESS;
    }

    *head = (*head)->next;
    free((*head)->prev);
    (*head)->prev = NULL;
    return SUCCESS;
}

/*
 * Compares two big numbers
 * Returns : 1 if first is greater, 2 if second is greater
 */
int is_grater(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2)
{
    Dlist *t1 = *head1, *t2 = *head2;
    int c1 = 0, c2 = 0;

    while (t1) 
    { 
        c1++; t1 = t1->next; 
    }
    while (t2) 
    { 
        c2++; t2 = t2->next; 
    }

    if (c1 > c2) 
    return 1;
    if (c2 > c1) 
    return 2;

    t1 = *head1;
    t2 = *head2;

    while (t1)
    {
        if (t1->data > t2->data) 
        return 1;
        if (t1->data < t2->data) 
        return 2;
        t1 = t1->next;
        t2 = t2->next;
    }
    return 1;
}

/*
 * Inserts node at end of list
 */
int insert_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    if (!new) return FAILURE;

    new->data = data;
    new->next = NULL;
    new->prev = *tail;

    if (*tail)
        (*tail)->next = new;
    else
        *head = new;

    *tail = new;
    return SUCCESS;
}

/*
 * Deletes entire linked list
 */
int delete_list(Dlist **head, Dlist **tail)
{
    if (*head == NULL) return FAILURE;

    while (*head)
    {
        Dlist *temp = *head;
        *head = (*head)->next;
        free(temp);
        if (*head)
        (*head)->prev = NULL;
    }
    *tail = NULL;
    return SUCCESS;
}
