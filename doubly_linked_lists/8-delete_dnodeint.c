#include <stdlib.h>
#include "lists.h"

/**
 * delete_dnodeint_at_index - deletes a node in a doubly linked list
 * @head: pointer to head node
 * @index: index to delete
 *
 * Return: returns 1 on success, -1 if fails
 */

int delete_dnodeint_at_index(dlistint_t **head, unsigned int index)
{
	dlistint_t *pointer;
	unsigned int count = 0;

	pointer = *head;

	if (pointer == NULL)
	{
		return (-1);
	}
	while (count < index && pointer != NULL)
	{
		pointer = pointer->next;
		count++;
	}
	if (pointer == NULL)
	{
		return (-1);
	}
	if (pointer->prev == NULL)
	{
		*head = pointer->next;

		if (*head != NULL)
		{
			(*head)->prev = NULL;
		}
		free(pointer);
		return (1);
	}
	if (pointer->next != NULL)
	{
		pointer->next->prev = pointer->prev;
	}
	pointer->prev->next = pointer->next;
	free(pointer);
	return (1);
}
