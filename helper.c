#include "apc.h"

int validate_CL_arguments(int argc, char *argv[])
{
    int i, start;

    // Validate the number of command line arguments
    if(argc != 4)
    {
        printf(RED "E:" RESET "Invalid number of arguments\n");
        return FAILURE;
    }

    // Validate both operands and check for an optional sign
    for(int arg = 1; arg <= 3; arg += 2)
    {
        if(argv[arg][0] == '\0')
        {
            printf(RED "E:" RESET "Invalid operand, the operands must contain atleast one digit\n");
            return FAILURE;
        }

        // Skip the optional signs to validate the digits
        start = (argv[arg][0] == '+' || argv[arg][0] == '-') ? 1 : 0;

        if(argv[arg][start] == '\0')
        {
            printf(RED "E:" RESET "Invalid operand, the operands must contain atleast one digit\n");
            return FAILURE;
        }

        // Check whether the operand contains only numeric digits
        for(i = start; argv[arg][i] != '\0'; i++)
        {
            if(!isdigit((unsigned char)argv[arg][i]))
            {
                printf(RED "E:" RESET "Invalid operand, the operands must contain atleast one digit\n");
                return FAILURE;
            }
        }
    }

    // Validate the operator
    if(strlen(argv[2]) != 1 || !(argv[2][0] == '+' || argv[2][0] == '-' || argv[2][0] == 'x' || argv[2][0] == 'X' || argv[2][0] == '/'))
    {
        printf(RED "E:" RESET "Invalid operator(the operator must be any one of these: +, -, x or X, /)\n");
        return FAILURE;
    }

    return SUCCESS;
}

int insert_last(Dlist **head, Dlist **tail, int data)
{
    // Allocate memory for a new node
    Dlist *new_node = malloc(sizeof(Dlist));

    if(new_node == NULL)
    {
        printf(RED "E:" RESET "Memory allocation failed\n");
        return FAILURE;
    }

    new_node->data = data;
    new_node->prev = NULL;
    new_node->next = NULL;

    // Insert the first node into an empty list
    if(*head == NULL)
    {
        *head = new_node;
        *tail = new_node;

        return SUCCESS;
    }

    // Link the new node at the end of the list
    new_node->prev = *tail;
    (*tail)->next = new_node;
    *tail = new_node;

    return SUCCESS;
}

int insert_operand(const char *operand, Dlist **head, Dlist **tail)
{
    int i, digit;

    // Skip the optional sign and insert each digit into the linked list
    for(i = (operand[0] == '+' || operand[0] == '-') ? 1 : 0; operand[i] != '\0'; i++)
    {
        digit = operand[i] - '0';
        if(insert_last(head, tail, digit) == FAILURE)
        {
            printf(RED "E:" RESET "Digit insertion failed\n");
            return FAILURE;
        }
    }

    return SUCCESS;
}

int delete_list(Dlist **head, Dlist **tail)
{
    if(*head == NULL && *tail == NULL)
        return SUCCESS;

    // Traverse the list and free the allocated nodes
    Dlist *temp = *head;
        
    while(temp->next != NULL)
    {
        temp = temp->next;
        free(temp->prev);
    }
    free(temp);

    // Reset head and tail after freeing the list
    *head = *tail = NULL;
    
    return SUCCESS;
}

void print_list(Dlist *head)
{
    if(head == NULL)
        return;

    // Traverse the list and print each digit
    while(head != NULL)
    {
        printf("%d", head->data);
        head = head->next;
    }
    printf("\n");
}

int insert_first(Dlist **head, Dlist **tail, int data)
{
    // Allocate memory for a new node
    Dlist *new_node = malloc(sizeof(Dlist));
    
    if(new_node == NULL)
    {
        printf(RED "E:" RESET "Memory allocation failed\n");
        return FAILURE;
    }

    new_node->data = data;
    new_node->prev = NULL;
    new_node->next = NULL;

    // Insert first node into an empty list
    if(*head == NULL)
    {
        *head = new_node;
        *tail = new_node;

        return SUCCESS;
    }

    // Link the new node at the beginning of the list
    new_node->next = *head;
    (*head)->prev = new_node;
    *head = new_node;

    return SUCCESS;
}

int compare_lists(Dlist *head1, Dlist *head2)
{
    int len1 = 0, len2 = 0;

    // Ignore leading zeros before comparing the digits
    while(head1->data == 0 && head1->next != NULL)
        head1 = head1->next;

    while(head2->data == 0 && head2->next != NULL)
        head2 = head2->next;

    // Calculate the number of digits in both operands
    Dlist *temp1 = head1, *temp2 = head2;

    while(temp1 != NULL)
    {
        len1++;
        temp1 = temp1->next;
    }

    while(temp2 != NULL)
    {
        len2++;
        temp2 = temp2->next;
    }

    // Compare the operands based on their lengths
    if(len1 > len2)
        return 1;
    else if(len2 > len1)
        return -1;
    else
    {
        // If lengths are equal, compare digits from left to right
        while(head1 != NULL && head2 != NULL)
        {
            if(head1->data == head2->data)
            {
                head1 = head1->next;
                head2 = head2->next;
            }
            else if(head1->data > head2->data)
                return 1;
            else
                return -1;
        }
        return 0;
    }
}

int remove_leading_zeros(Dlist **head, Dlist **tail)
{
    if(*head == NULL)
        return SUCCESS;

    // Retain atleast one node when the number is zero
    if((*head)->next == NULL)
        return SUCCESS;

    // Remove leading zero nodes while retaining the last digit
    while(*head != *tail && (*head)->data == 0)
    {
        Dlist *temp;
        temp = *head;
        *head = (*head)->next;
        (*head)->prev = NULL;
        free(temp);
    }

    return SUCCESS;
}