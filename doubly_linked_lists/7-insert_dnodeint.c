#include <stdlib.h>
#include "lists.h"

/**
 * insert_dnodeint_at_index - insert new node at given position
 * @h:pointer to pointer head node
 * @idx: index value to insert node
 * @n: integer value to store
 *
 * Return: new node or NULL if fail
 */

dlistint_t *insert_dnodeint_at_index(dlistint_t **h, unsigned int idx, int n)
{
	unsigned int count = 0;
	dlistint_t *pointer, *new_node, *previous = NULL;

	new_node = malloc(sizeof(dlistint_t));
	if (new_node == NULL)
		return (NULL);
	new_node->n = n;
	new_node->next = NULL;
	new_node->prev = NULL;

	if (idx == 0)
	{
		new_node->next = *h;
			if (*h != NULL)
				(*h)->prev = new_node;
		*h = new_node;
		return (new_node);
	}

	pointer = *h;
	while (count < idx && pointer != NULL)
	{
		previous = pointer;
		pointer = pointer->next;
		count++;
	}

	if (pointer == NULL && count < idx)
	{
		free(new_node);
		return (NULL);
	}
	new_node->prev = previous;
	new_node->next = pointer;
	if (pointer != NULL)
		pointer->prev = new_node;
	previous->next = new_node;
	return (new_node);
}
