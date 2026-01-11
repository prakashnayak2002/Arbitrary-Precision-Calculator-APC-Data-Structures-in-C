#include "APC_header.h"

/*=============================================================================================================
Name : PRAKASH NAYAK
Date : 8 / 01 / 2026
Batch Id : 250260B_063
Project Name : Arbitrary Precision Calculator(APC)
Discription : To perform the mathematical operations on integers of Infinite length by using Double linked lists
================================================================================================================ */ 

/* -------------------------------------------------
   Global sign flags set during input validation
   sign_flag1 → sign of first operand
   sign_flag2 → sign of second operand
------------------------------------------------- */
extern int sign_flag1;
extern int sign_flag2;

/* Final result sign (1 = positive, -1 = negative) */
int sign = 1;

int main(int argc, char *argv[])
{
    /* Doubly linked lists for operands and result */
    Dlist *head1 = NULL, *tail1 = NULL;
    Dlist *head2 = NULL, *tail2 = NULL;
    Dlist *res_head = NULL, *res_tail = NULL;

    /* Validate command-line arguments
       Format expected: ./a.out <num1> <op> <num2> */
    if (validation(argc, argv) != SUCCESS)
        return 0;

    /* Convert input strings to linked list representation */
    string_to_integer(&head1, &tail1, argv, 1);
    string_to_integer(&head2, &tail2, argv, 3);

    /* Remove leading zeros from operands */
    remove_trailing_zeros(&head1, &tail1);
    remove_trailing_zeros(&head2, &tail2);

    /* Select operation based on operator */
    switch (argv[2][0])
    {
        /* ================= ADDITION ================= */
        case '+':
        {
            /* If both operands are negative, result is negative */
            if (sign_flag1 == -1 && sign_flag2 == -1)
                sign = -1;

            /* Same sign → normal addition */
            if (sign_flag1 * sign_flag2 == 1)
            {
                apc_addition(head1, tail1, head2, tail2,&res_head, &res_tail);
            }
            /* Different signs → subtraction */
            else
            {
                /* Find larger number to decide result sign */
                int ret = is_grater(&head1, &tail1, &head2, &tail2);

                apc_substraction(head1, tail1, head2, tail2,&res_head, &res_tail);

                /* Remove leading zeros from result */
                remove_trailing_zeros(&res_head, &res_tail);

                /* Result sign depends on larger operand */
                sign = (ret == 1) ? sign_flag1 : sign_flag2;
            }

            /* Print result */
            printf("Addition of %s and %s is ", argv[1], argv[3]);

            if (sign == -1 && res_head != NULL)
                printf("-");

            print_list(res_head);
            break;
        }

        /* ================= SUBTRACTION ================= */
        case '-':
        {
            printf("Subtraction of %s from %s is ", argv[1], argv[3]);

            /* Compare operands to decide sign */
            int ret = is_grater(&head1, &tail1, &head2, &tail2);

            /* Same sign → subtraction */
            if (sign_flag1 * sign_flag2 == 1)
                apc_substraction(head1, tail1, head2, tail2,&res_head, &res_tail);
            /* Different signs → addition */
            else
                apc_addition(head1, tail1, head2, tail2,&res_head, &res_tail);

            /* Decide final sign based on cases */
            if (sign_flag1 == 1 && sign_flag2 == 1 && ret == 2)
                sign = -1;
            else if (sign_flag1 == 1 && sign_flag2 == 1 && ret == 1)
                sign = 1;
            else if (sign_flag1 * sign_flag2 == 1 && ret == 1)
                sign = -1;
            else if (sign_flag1 == 1 && sign_flag2 == -1)
                sign = 1;
            else if (sign_flag1 == -1 && sign_flag2 == 1)
                sign = -1;

            /* Remove leading zeros from result */
            remove_trailing_zeros(&res_head, &res_tail);

            /* Print sign only if result is non-zero */
            if (sign == -1 && res_head != NULL && res_head->data != 0)
                printf("-");

            print_list(res_head);
            break;
        }

        /* ================= MULTIPLICATION ================= */
        case 'x':
        {
            /* Perform multiplication */
            apc_multiplication(head1, tail1, head2, tail2,&res_head, &res_tail);

            printf("Multiplication of %s and %s is ", argv[1], argv[3]);

            /* If signs differ, result is negative */
            if (sign_flag1 * sign_flag2 == -1 && res_head != NULL)
                printf("-");

            print_list(res_head);
            break;
        }

        /* ================= DIVISION ================= */
        case '/':
        {
            /* Perform division */
            apc_division(&head1, &tail1, &head2, &tail2,&res_head, &res_tail);

            /* If dividend < divisor */
            if (2 == is_grater(&head1, &tail1, &head2, &tail2))
            {
                printf("Division of %s and %s is ", argv[1], argv[3]);
                remove_trailing_zeros(&res_head, &res_tail);
                print_list(res_head);
                break;
            }

            printf("Division of %s and %s is ", argv[1], argv[3]);

            /* Result sign depends on operand signs */
            if (sign_flag1 * sign_flag2 == -1 && res_head != NULL)
                printf("-");

            remove_trailing_zeros(&res_head, &res_tail);
            print_list(res_head);
            break;
        }
    }
    /*Deletion of all the lists finaly*/
    delete_list(&head1 , &tail1);
    delete_list(&head2 , &tail2);
    delete_list(&res_head ,&res_tail);
    /* New line after result */
    printf("\n");
    return 0;
}
