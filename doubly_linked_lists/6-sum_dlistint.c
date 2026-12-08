#include <stdlib.h>
#include "lists.h"

/**
 * sum_dlistint - Add the sum of every node in doubly linked list
 * @head: pointer to head of node
 *
 * Return: returns the total of the linked list
 */

int sum_dlistint(dlistint_t *head)
{
	int total = 0;
	dlistint_t *pointer;

	pointer = head;

	while (pointer != NULL)
	{
		total += pointer->n;
		pointer = pointer->next;
	}
	return (total);
}
