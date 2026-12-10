#include <stdio.h>
#include "hash_tables.h"

/**
 * hash_table_print - prints a hash table
 * @ht: pointer to the hash table
 */
void hash_table_print(const hash_table_t *ht)
{
	unsigned long int index;
	hash_node_t *current;
	int printed;

	printed = 0;

	if (ht == NULL)
	{
		return;
	}
	printf("{");
	index = 0;

	while (index < ht->size)
	{
		current = ht->array[index];
		if (current != NULL)
		{
			while (current != NULL)
			{
				if (printed > 0)
				{
					printf(", ");
				}
				printf("'%s': '%s'", current->key, current->value);
				printed = 1;

				current = current->next;
			}
		}
		index++;
	}
	printf("}\n");

}
