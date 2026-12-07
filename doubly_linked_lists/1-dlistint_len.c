#include "lists.h"

/**
 * dlistint_len - returns the number of elements in a doubll linked list.
 * @h: pointer to head of node
 *
 * Return: number of elements in the list
 */

size_t dlistint_len(const dlistint_t *h)
{
	size_t count = 0;

	while (h != NULL)
	{
		count++;
		h = h->next;
	}
	return (count);
}
