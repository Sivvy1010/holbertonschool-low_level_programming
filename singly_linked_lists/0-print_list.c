#include <stdio.h>
#include "lists.h"

/**
 * print_list - prints elements of a linked list
 * @h: Head of node
 * Return: count
 */

size_t print_list(const list_t *h)
{
	size_t count;

	count = 0;

	while (h != NULL)
	{
		if (h->str == NULL)
		{
			printf("[0] (nil)\n");
		}
		else
		{
			printf("[%u] %s\n", h->len, h->str);
		}
		h = h->next;
		count = count + 1;
	}
	return (count);
}

