#include <stdlib.h>
#include "lists.h"

/**
 * add_dnodeint_end - add a new node at the end of a doubly linked list
 * @head: pointer to head node
 * @n: integer value passed to function
 *
 * Return: returns new node at the end of a doubly linked list
 */

dlistint_t *add_dnodeint_end(dlistint_t **head, const int n)
{
	dlistint_t *new_pointer;
	dlistint_t *new_node;

	new_node = malloc(sizeof(dlistint_t));

	if (new_node == NULL)
	{
		return (NULL);
	}
	new_node->n = n;
	new_node->next = NULL;

	if (*head == NULL)
	{
		new_node->prev = NULL;
		*head = new_node;
		return (new_node);
	}
	else
	{
		new_pointer = *head;
	}

	while (new_pointer->next != NULL)
	{
		new_pointer = new_pointer->next;
	}
	new_pointer->next = new_node;
	new_node->prev = new_pointer;
	return (new_node);
}
