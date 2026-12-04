#include "apc.h"

int subtraction(Dlist *tail1, Dlist *tail2, Dlist **headR, Dlist **tailR)
{
    int result = 0, borrow = 0, digit1 = 0;

    // Perform digit-wise subtraction starting from the least significant digits
    while(tail1 != NULL || tail2 != NULL)
    {
        if(tail1 != NULL)
            digit1 = tail1->data;

        // Reduce the current digit if a borrow was carried from the previous position
        if(tail1 != NULL && borrow == 1)
            digit1 = digit1 - 1;
        
        if(tail1 != NULL && tail2 != NULL)
        {
            if(digit1 >= tail2->data)
            {
                result = digit1 - tail2->data;
                borrow = 0;
            }
            else
            {
                // Borrow from the next higher digit
                result = (digit1 + 10) - tail2->data;
                borrow = 1;
            }
            tail1 = tail1->prev;
            tail2 = tail2->prev;
        }
        else if(tail1 != NULL && tail2 == NULL)
        {
            // Handle remaining digits after the second operad is exhausted
            if(digit1 == -1)
                result = digit1 + 10;
            else    
            {
                result = digit1;
                borrow = 0;
            }
            
            tail1 = tail1->prev;
        }
        else if(tail1 == NULL && tail2 != NULL)
        {
            delete_list(headR, tailR);
            return FAILURE;
        }

        // Insert each result digit at the beginning of the list
        if(insert_first(headR, tailR, result) == FAILURE)
        {
            printf(RED "E:" RESET "Result insertion failed\n");
            delete_list(headR, tailR);
            return FAILURE;
        }
    }

    return SUCCESS;
}
