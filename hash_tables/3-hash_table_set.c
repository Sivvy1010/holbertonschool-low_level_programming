#include <stdlib.h>
#include <string.h>
#include "hash_tables.h"

/**
 * hash_table_set - inserts a new node in the hash table
 * @ht: pointer to hash table
 * @key: key to insert into hash table
 * @value: value in the table
 *
 * Return: 1 on success, 0 on fail.
 */

int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	unsigned long int index;
	hash_node_t *temp;
	hash_node_t *new_node;
	hash_node_t *current;
	char *new_value;

	if (ht == NULL)
	{
		return (0);
	}

	if (key == NULL)
	{
		return (0);
	}
	if (*key == '\0')
	{
		return (0);
	}

	if (value == NULL)
	{
		return (0);
	}
	index = key_index((const unsigned char *)key, ht->size);
	current = ht->array[index];

	while (current != NULL && strcmp(current->key, key) != 0)
	{
		current = current->next;
	}
	if (current != NULL)
	{
		new_value = strdup(value);
		if (new_value == NULL)
		{
			return (0);
		}
		free(current->value);
		current->value = new_value;
		
		return (1);
	}

	new_node = malloc(sizeof(hash_node_t));
	if (new_node == NULL)
	{
    	return (0);
	}

	new_node->key = strdup(key);
	new_node->value = strdup(value);

	if (new_node->key == NULL)
	{
		free(new_node);
		return (0);
	}
	if (new_node->value == NULL)
	{
		free(new_node->key);
		free(new_node);
		return (0);
	}
	temp = ht->array[index];
	new_node->next = temp;
	ht->array[index] = new_node;

	return (1);
}
