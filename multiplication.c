#include "apc.h"

int multiplication(Dlist *tail1, Dlist *tail2, Dlist **headR, Dlist **tailR)
{
    int result = 0, carry = 0, count = 0, data = 0, i = 0;
    Dlist *temp1, *temp2;
    Dlist *headPP = NULL, *tailPP = NULL;
    Dlist *headAR = NULL, *tailAR = NULL;
    Dlist *headTemp = NULL, *tailTemp = NULL;

    *headR = NULL;
    *tailR = NULL;

    temp1 = tail1;
    temp2 = tail2;

    // Generate partial product by multiplying each digit of the second operand
    while(temp2)
    {
        carry = 0;

        while(temp1)
        {
            // Multiply individual digits and calculate the carry
            data = temp1->data * temp2->data + carry;
            result = data % 10;
            carry = data / 10;

            temp1 = temp1->prev;

            // Insert the result digit at the beginning of the partial product
            if(insert_first(&headPP, &tailPP, result) == FAILURE)
            {
                printf(RED "E:" RESET "Digit insertion failed\n");
                goto cleanup;
            }
        }

        if(carry)
        {
            // Insert the remaining carry if present
            if(insert_first(&headPP, &tailPP, carry) == FAILURE)
            {
                printf(RED "E:" RESET "Carry insertion failed\n");
                goto cleanup;
            }
        }
        
        // Store the first partial product as the accumulated result
        if(headAR == NULL && tailAR == NULL)
        {
            headAR = headPP;
            tailAR = tailPP;
            headPP = tailPP = NULL;
        }
        else
        {
            // Shift the partial product by appending zeros
            if(count)
            {
                for(i = 0; i < count; i++)
                {
                    if(insert_last(&headPP, &tailPP, 0) == FAILURE)
                    {
                        printf(RED "E:" RESET "Zero insertion failed\n");
                        goto cleanup;
                    }
                }
            }

            // Add the current partial product to the accumulated result
            if(addition(tailAR, tailPP, &headTemp, &tailTemp) == FAILURE)
            {
                printf(RED "E:" RESET "Addition of partial products failed\n");
                goto cleanup;
            }

            delete_list(&headAR, &tailAR);
            delete_list(&headPP, &tailPP);

            // Update the accumulated result with the new sum
            headAR = headTemp;
            tailAR = tailTemp;
            headTemp = tailTemp = NULL;
        }

        count++;
        temp2 = temp2->prev;
        temp1 = tail1;
    }

    *headR = headAR;
    *tailR = tailAR;

    return SUCCESS;

// Free all the temoroary lists if an operation fails
cleanup:

    delete_list(&headPP, &tailPP);
    delete_list(&headAR, &tailAR);
    delete_list(&headTemp, &tailTemp);

    *headR = NULL;
    *tailR = NULL;

    return FAILURE;
}
