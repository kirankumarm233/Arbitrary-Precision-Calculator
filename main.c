/* 

DOCUMENTATION:
NAME        : Kiran Kumar M
ID          : 26012_084
START DATE  : 
END DATE    : 
DESCRIPTION : Project 2 - Arbitrary Precision Calculator

SAMPLE INPUT AND SAMPLE OUTPUT

Sample 1: Addition with carry

INPUT:

./APC.out 9999 + 9999

OUTPUT: 

19998

Sample 2: Subtraction with negative result

INPUT:

./APC.out 100 - 150

OUTPUT: 

-50

Sample 3: Multiplication with negative operands

INPUT:

./APC.out -12 x -5

OUTPUT: 

60

Sample 4: Division

INPUT:

./APC.out 1000 / 3

OUTPUT: 

333

Sample 5: Invalid operand

INPUT:

./APC.out 12a + 5

OUTPUT: 

E:Invalid operand, the operands must contain atleast one digit
E:Command Line arguments validation failed

*/

#include"apc.h"

// Function to determine the sign of the operand
static int operand_sign(const char *s)
{
    return (s[0] == '-') ? -1 : 1;
}

int main(int argc, char *argv[])
{
    Dlist *head1 = NULL, *tail1 = NULL;
    Dlist *head2 = NULL, *tail2 = NULL;
    Dlist *headR = NULL, *tailR = NULL;
    int sign1, sign2, result_sign = 1, cmp, status = SUCCESS;
    char op; 

    if(validate_CL_arguments(argc, argv) == FAILURE)
    {
        printf(RED "E:" RESET "Command Line arguments validation failed\n");
        return FAILURE;
    }

    sign1 = operand_sign(argv[1]);
    sign2 = operand_sign(argv[3]);

    op = argv[2][0];

    // Extract the signs and insert only the digits into the lists
    if(insert_operand(argv[1], &head1, &tail1) == FAILURE || insert_operand(argv[3], &head2, &tail2) == FAILURE)
    {
        printf(RED "E:" RESET "Operand insertion failed\n");
        status = FAILURE;
        goto cleanup;
    }

    // Remove leading zeros from both operands
    remove_leading_zeros(&head1, &tail1);
    remove_leading_zeros(&head2, &tail2);

    if(head1->data == 0 && head1->next == NULL)
        sign1 = 1;

    if(head2->data == 0 && head2->next == NULL)
        sign2 = 1;

    switch(op)
    {
        case '+':
        {
            // if signs are equal, add the digits otherwise subtract the smaller digit from the larger
            if(sign1 == sign2)
            {
                result_sign = sign1;
                status = addition(tail1, tail2, &headR, &tailR);
            }
            else
            {
                cmp = compare_lists(head1, head2);

                if(cmp == 0)
                {
                    status = insert_last(&headR, &tailR, 0);
                    result_sign = 1;
                }
                else if(cmp > 0)
                {
                    result_sign = sign1;
                    status = subtraction(tail1, tail2, &headR, &tailR);
                }
                else
                {
                    result_sign = sign2;
                    status = subtraction(tail2, tail1, &headR, &tailR);
                }
            }

            if(status == FAILURE)
                printf(RED "E:" RESET "Addition/Subtraction operation failed\n");

            break;
        }

        case '-':
        {
            // Convert subtraction into addition by reversing the second operand's sign
            sign2 = -sign2;

            if(sign1 == sign2)
            {
                result_sign = sign1;
                status = addition(tail1, tail2, &headR, &tailR);
            }
            else
            {
                cmp = compare_lists(head1, head2);

                if(cmp == 0)
                {
                    status = insert_last(&headR, &tailR, 0);
                    result_sign = 1;
                }
                else if(cmp > 0)
                {
                    result_sign = sign1;
                    status = subtraction(tail1, tail2, &headR, &tailR);
                }
                else
                {
                    result_sign = sign2;
                    status = subtraction(tail2, tail1, &headR, &tailR);
                }
            }

            if(status == FAILURE)
                printf(RED "E:" RESET "Addition/Subtraction operation failed\n");

            break;
        }

        case 'x':
        case 'X':
        {
            // Determine the result sign using the signs of both operands
            result_sign = sign1 * sign2;
            status = multiplication(tail1, tail2, &headR, &tailR);

            if(status == FAILURE)
                printf(RED "E:" RESET "Multiplication operation failed\n");

            break;
        }

        case '/':
        {
            // Determine the result sign using the signs of both operands
            result_sign = sign1 * sign2;
            status = division(head1, head2, &headR, &tailR);

            if(status == FAILURE)
                printf(RED "E:" RESET "Division operation failed\n");

            break;
        }

        default:
        {
            printf(RED "E:" RESET "Invalid operator\n");
            status = FAILURE;
        }
    }

    if(status == FAILURE)
        goto cleanup;

    // Remove leading zeros from the final result
    remove_leading_zeros(&headR, &tailR);

    // Print the negative sign only when the result is non-zero and negative
    if(headR != NULL && !(headR->data == 0 && headR->next == NULL) && result_sign < 0)
        printf("-");

    print_list(headR);

// Free all allocated linked-list nodes before exiting
cleanup:

    delete_list(&head1, &tail1);
    delete_list(&head2, &tail2);
    delete_list(&headR, &tailR);

    return status;
}