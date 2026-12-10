#include "hash_tables.h"

/**
 * key_index - creates a key index
 * @key: char key to use in hash
 * @size: the size of the array
 *
 * Return: the index to use in the array
 */

unsigned long int key_index(const unsigned char *key, unsigned long int size)
{
	unsigned long int hash_value;

	hash_value = hash_djb2(key);
	hash_value = hash_value % size;

	return (hash_value);
}
