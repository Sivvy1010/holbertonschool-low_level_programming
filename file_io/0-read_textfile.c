#include <stddef.h>	/* NULL */
#include <sys/types.h>	/* ssize_t */
#include <fcntl.h>	/* open(), O_RDONLY */
#include <unistd.h>	/* read(), write(), close(), STDOUT_FILENO */
#include "main.h"	/* prototypes */

/**
 * read_textfile - reads a text file and prints it
 * @filename: pointer to the filename to be opened
 * @letters: maximum number of bytes the caller wants read and printed.
 *
 * Return: Total number of bytes printed, or 0 on failure.
 */

ssize_t read_textfile(const char *filename, size_t letters)
{
	int fd;
	char buffer[1024];
	ssize_t bytes_read;
	size_t bytes_to_read;
	ssize_t bytes_written;
	size_t bytes_remaining;
	ssize_t total_bytes_written = 0;

	if (filename == NULL)
	{
		return (0);
	}
	fd = open(filename, O_RDONLY);
	bytes_remaining = letters;
	if (fd == -1)
	{
		return (0);
	}
	while (bytes_remaining > 0)
	{
		if (bytes_remaining < sizeof(buffer))
		{
			bytes_to_read = bytes_remaining;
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
		if (bytes_read == 0)
		{
			break;
		}
		bytes_written = write(STDOUT_FILENO, buffer, bytes_read);
		if (bytes_written != bytes_read)
		{
			close(fd);
			return (0);
		}
		total_bytes_written = total_bytes_written + bytes_written;
		bytes_remaining = bytes_remaining - bytes_read;
	}
	close(fd);
	return (total_bytes_written);
}
