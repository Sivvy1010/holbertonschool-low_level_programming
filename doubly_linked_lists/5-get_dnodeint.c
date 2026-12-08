#include <stdlib.h>
#include "lists.h"

/**
 * get_dnodeint_at_index - retrieve a node at an index
 * @head: pointer to head node
 * @index: index to retrieve
 *
 * Return: a pointer to the node at that index or NULL if does not exist
 */

dlistint_t *get_dnodeint_at_index(dlistint_t *head, unsigned int index)
{
	dlistint_t *pointer;
	unsigned int count = 0;

	if (head == NULL)
	{
		return (NULL);
	}
	pointer = head;

	if (count == index)
	{
		return (pointer);
	}
	else
	{
		while (count < index && pointer != NULL)
		{
			pointer = pointer->next;
			count++;
		}
		return (pointer);
	}
}
