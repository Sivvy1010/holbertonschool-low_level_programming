#include <stdlib.h>
#include "lists.h"

/**
 * free_dlistint - free's all nodes in a doubly linked list
 * @head: pointer to head node
 */

void free_dlistint(dlistint_t *head)
{
	dlistint_t *new_pointer;
	dlistint_t *temp;

	if (head == NULL)
	{
		return;
	}
	new_pointer = head->next;

	free(head);

	while (new_pointer != NULL)
	{
		temp = new_pointer->next;
		free(new_pointer);
		new_pointer = temp;
	}
}
