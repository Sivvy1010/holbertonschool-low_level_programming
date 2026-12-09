#include "hash_tables.h"

/**
 * hash_djb2 - creates a hash value of string
 * @str: string to calculate hash from
 *
 * Return: the calculated hash value
 */

unsigned long int hash_djb2(const unsigned char *str)
{
	unsigned long int hash;
	unsigned long int hash_value;
	int c;

	hash = 5381;
	c = *str;

	while (c != '\0')
	{
		hash_value = hash;
		hash = ((hash_value * 32) + hash + c);
		str++;
		c = *str;
	}
	return (hash);
}
