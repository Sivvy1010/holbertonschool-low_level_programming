#include "lists.h"

/**
 * free_list - function that frees list_t
 * @head: address of lists head pointer
 */

void free_list(list_t *head)
{
	list_t *next;

	while (head != NULL)
	{
		next = head->next;
		free(head->str);
		free(head);
		head = next;
	}
}
