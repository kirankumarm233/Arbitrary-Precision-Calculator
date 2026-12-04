#include "apc.h"

int division(Dlist *head1, Dlist *head2, Dlist **headR, Dlist **tailR)
{
    int count = 0, flag = 1;

    Dlist *temp1 = head1, *temp2 = head2;
    Dlist *tail2 = head2;
    Dlist *headRem = NULL, *tailRem = NULL;
    Dlist *headTRes = NULL, *tailTRes = NULL;

    *headR = NULL;
    *tailR = NULL;

    // Check whether the division is zero
    while(temp2 != NULL)
    {
        if(temp2->data != 0)
        {
            flag = 0;
            break;
        }
        temp2 = temp2->next;
    }
    if(flag)
    {
        printf(RED "E:" RESET "Division by zero\n");
        return FAILURE;
    }

    // Find the tail of the divisior for subtraction
    while(tail2->next != NULL)
        tail2 = tail2->next;

    // Process each digit of the dividend from left to right
    while(temp1 != NULL)
    {
        // Append the next dividend digit to the remainder
        if(insert_last(&headRem, &tailRem, temp1->data) == FAILURE)
        {
            printf(RED "E:" RESET "Digit insertion failed\n");
            goto cleanup;
        }

        // Remove the leading zeros from the current remainder
        remove_leading_zeros(&headRem, &tailRem);

        count = 0;

        // Repeatedly subtract the divisor to calculate the quotient digit
        while(compare_lists(headRem, head2) >= 0)
        {
            if(subtraction(tailRem, tail2, &headTRes, &tailTRes) == FAILURE)
            {
                printf(RED "E:" RESET "Remainder calculation failed\n");
                goto cleanup;
            }

            delete_list(&headRem, &tailRem);

            // Update the remainder with the subtraction result
            headRem = headTRes;
            tailRem = tailTRes;
            headTRes = tailTRes = NULL;

            count++;
        }

        // Insert the calculated quotient digit
        if(insert_last(headR, tailR, count) == FAILURE)
        {
            printf(RED "E:" RESET "Quotient insertion failed\n");
            goto cleanup;
        }

        temp1 = temp1->next;
    }

    delete_list(&headRem, &tailRem);

    return SUCCESS;

// Free all allocated lists if division fails
cleanup:

    delete_list(&headRem, &tailRem);
    delete_list(&headTRes, &tailTRes);
    delete_list(headR, tailR);

    *headR = NULL;
    *tailR = NULL;

    return FAILURE;
}