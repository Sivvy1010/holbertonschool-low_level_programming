#include <stddef.h>		/* NULL */
#include <sys/types.h>		/* ssize_t */
#include <sys/stat.h>		/* file permissions */
#include <fcntl.h>		/* open(), flags */
#include <unistd.h>		/* write(), close() */
#include <string.h>		/* strlen */

/**
 * create_file - creates a file
 * @filename: filename to create
 * @text_content: contents of file
 *
 * Return: 1 on success, -1 on fail
 */

int create_file(const char *filename, char *text_content)
{
	int fd;
	ssize_t length;
	ssize_t bytes_written;

	if (filename == NULL)
	{
		return (-1);
	}

	fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0600);

	if (fd == -1)
	{
		return (-1);
	}

	if (text_content == NULL)
	{
		length = 0;
	}
	else
	{
		length = strlen(text_content);
	}

	if (length > 0)
	{
		bytes_written = write(fd, text_content, length);
		if (bytes_written != length)
		{
			close(fd);
			return (-1);
		}
	}
	if (close(fd) == -1)
	{
		return (-1);
	}
	return (1);
}
