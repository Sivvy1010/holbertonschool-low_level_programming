#include <stddef.h>	/* NULL */
#include <sys/types.h>	/* ssize_t */
#include <fcntl.h>	/* open(), O_RDONLY */
#include <unistd.h>	/* read(), write(), close(), STDOUT_FILENO */
#include "main.h"	/* prototypes */

/**
 * read_textfile - reads a text file and prints it
 * @filename: pointer to the filename to be opened
 * @letters: the number of bytes to read and print
 *
 * Return: bytes_read of 0 if failed
 */

ssize_t read_textfile(const char *filename, size_t letters)
{
	int fd;
	char buffer[1024];
	ssize_t bytes_read;
	size_t bytes_to_read;
	ssize_t bytes_written;

	if (filename == NULL)
	{
		return (0);
	}
	fd = open(filename, O_RDONLY);
	if (fd == -1)
	{
		return (0);
	}
	if (letters < sizeof(buffer))
	{
		bytes_to_read = letters;
	}
	else
	{
		bytes_to_read = sizeof(buffer);
	}
	bytes_read = read(fd, buffer, bytes_to_read);
	if (bytes_read == -1)
	{
		close(fd);
		return (0);
	}
	bytes_written = write(STDOUT_FILENO, buffer, bytes_read);
	if (bytes_written != bytes_read)
	{
		close(fd);
		return (0);
	}
	close(fd);
	return (bytes_read);
}
