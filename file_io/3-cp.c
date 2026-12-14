#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

/**
 * check_arguments - checks if the argument is 3
 * @argc: number of arguments
 */

void check_arguments(int argc)
{
	if (argc != 3)
	{
		dprintf(STDERR_FILENO, "Usage: cp file_from file_to\n");
		exit(97);
	}
}

/**
 * open_source_file - open source file
 * @filename: pointer to filename
 *
 * Return: file descriptor on success, exits on error
 */

int open_source_file(char *filename)
{
	int fd;

	if (filename == NULL)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file\n");
		exit(98);
	}
	fd = open(filename, O_RDONLY);

	if (fd == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n", filename);
		exit(98);
	}
	return (fd);
}

/**
 * open_destination_file - opens the destination file
 * @filename: pointer to filename
 *
 * Return:  file descriptor on success, exits on error
 */

int open_destination_file(char *filename)
{
	int fd;

	fd = open(filename, O_WRONLY | O_CREAT | O_TRUNC, 0664);

	if (fd == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't write to %s\n", filename);
		exit(99);
	}
	return (fd);
}

/**
 * copy_file - copies from source to destination
 * @source: integer source value
 * @dest: integer destination value
 * @source_filename: source filename
 * @dest_filename: destination filename
 */

void copy_file(int source, int dest, char *source_filename,
		char *dest_filename)
{
	char buffer[1024];
	ssize_t bytes_read;
	ssize_t bytes_written;

	bytes_read = read(source, buffer, sizeof(buffer));

	if (bytes_read == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't read from file %s\n",
				source_filename);
		exit(98);
	}

	while (bytes_read > 0)
	{
		bytes_written = write(dest, buffer, bytes_read);
		if (bytes_written != bytes_read)
		{
			dprintf(STDERR_FILENO, "Error: Can't write to %s\n",
					dest_filename);
			exit(99);
		}
		bytes_read = read(source, buffer, sizeof(buffer));

		if (bytes_read == -1)
		{
			dprintf(STDERR_FILENO, "Error: Can't read from file %s\n",
					source_filename);
			exit(98);
		}
	}

}

/**
 * main - copies the contents of one file to another
 * @argc: number of command-line arguments
 * @argv: array of command-line arguments
 *
 * Return: 0 on success
 */

int main(int argc, char *argv[])
{
	int source;
	int dest;

	check_arguments(argc);
	source = open_source_file(argv[1]);
	dest = open_destination_file(argv[2]);
	copy_file(source, dest, argv[1], argv[2]);

	if (close(source) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", source);
		exit(100);
	}
	if (close(dest) == -1)
	{
		dprintf(STDERR_FILENO, "Error: Can't close fd %d\n", dest);
		exit(100);
	}

	return (0);
}
