#include "lists.h"
/**
 * add_node_end - adds a new node at the end of list_t
 * @head: the address of the list head pointer
 * @str: strings
 * Return: the address of the new element or NULL if failed
 */
list_t *add_node_end(list_t **head, const char *str)
{
	list_t *new_node;
	unsigned int length = 0;
	list_t *current;

	if (head == NULL)
		return (NULL);
	new_node = malloc(sizeof(list_t));

	if (new_node == NULL)
		return (NULL);
	new_node->next = NULL;

	while (str[length] != '\0')
		length = length + 1;
	new_node->len = length;
	new_node->str = strdup(str);

	if (new_node->str == NULL)
	{
		free(new_node);
		return (NULL);
	}
	if (*head == NULL)
	{
		*head = new_node;
		return (new_node);
	}
	current = *head;

	while (current->next != NULL)
		current = current->next;
	current->next = new_node;

	return (new_node);
}
