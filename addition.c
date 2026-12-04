#include "apc.h"

int addition(Dlist *tail1, Dlist *tail2, Dlist **headR, Dlist **tailR)
{
    int result = 0, carry = 0;

    // Perform digit-wise addition starting from the least significant digits
    while(tail1 != NULL || tail2 != NULL)
    {
        if(tail1 != NULL && tail2 != NULL)
        {
            result = tail1->data + tail2->data + carry;
            tail1 = tail1->prev;
            tail2 = tail2->prev;
        }
        else if(tail1 != NULL && tail2 == NULL)
        {
            result = tail1->data + carry;
            tail1 = tail1->prev;
        }
        else if(tail1 == NULL && tail2 != NULL)
        {
            result = tail2->data + carry;
            tail2 = tail2->prev;
        }

        // Calculate the carry and extract the current result digit
        carry = result / 10;
        result = result % 10;

        // Insert each result digit at the beginning of the list
        if(insert_first(headR, tailR, result) == FAILURE)
        {
            printf(RED "E:" RESET "Result insertion failed\n");
            return FAILURE;
        }
    }

    // Insert the remaining carry if present
    if(carry == 1)
    {
        if(insert_first(headR, tailR, carry) == FAILURE)
        {
            printf(RED "E:" RESET "Carry insertion failed\n");
            return FAILURE;
        }
    }

    return SUCCESS;
}