#ifndef APC_H
#define APC_H

#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<string.h>

#define SUCCESS 0
#define FAILURE -1
#define RED   "\033[1;31m"
#define GREEN "\033[1;32m"
#define RESET "\033[0m"

typedef struct node
{
	int data;
	struct node *prev;
	struct node *next;
}Dlist;

int validate_CL_arguments(int argc, char *argv[]);
int insert_last(Dlist **head, Dlist **tail, int data);
int insert_operand(const char *operand, Dlist **head, Dlist **tail);
int delete_list(Dlist **head, Dlist **tail);
void print_list(Dlist *head);
int insert_first(Dlist **head, Dlist **tail, int data);
int compare_lists(Dlist *head1, Dlist *head2);
int remove_leading_zeros(Dlist **head, Dlist **tail);

int addition(Dlist *tail1, Dlist *tail2, Dlist **headR, Dlist **tailR);
int subtraction(Dlist *tail1, Dlist *tail2, Dlist **headR, Dlist **tailR);
int multiplication(Dlist *tail1, Dlist *tail2, Dlist **headR, Dlist **tailR);
int division(Dlist *head1, Dlist *head2, Dlist **headR, Dlist **tailR);

#endif