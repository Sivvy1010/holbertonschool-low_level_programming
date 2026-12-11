#include <stdlib.h>
#include <string.h>
#include "session.h"

session_t *session_create(const char *id, unsigned int uid, const unsigned char *data, size_t data_len)
{
	session_t *s;

	s = (session_t *)malloc(sizeof(*s));
	if (!s)
	{
		return NULL;
	}		

	/* Initialise members before attempting further allocations */
		s->id = NULL; /* Initialize id pointer */
		s->data = NULL; /* Initializse data pointer */
		s->data_len = 0; /* Initialize data length */

	s->id = malloc(strlen(id) + 1); /* Allocate memory for our own copy of the ID, strlen of id + 1 for the '\0' */

	if (s->id == NULL)
	{
		free(s); /* Release the session before returning becuase id allocation failed. */
		return NULL; /* if malloc fails to allocate memory, return NULL */
	}
	strcpy(s->id, id); /* Copy the callers id into our own allocated memory */
	s->uid = uid;

	if (data_len > 0) {
		s->data = (unsigned char *)malloc(data_len);
		if (!s->data) {
			/* Data allocation failed; s->data is NULL, so no data allocation to release */
    		free(s->id); /* Release the allocated ID */
    		free(s);     /* Release the session structure */
			return NULL;
		}
		memcpy(s->data, data, data_len);
		s->data_len = data_len;
	} else {
		s->data = NULL;
		s->data_len = 0;
	}

	return s;
}

int session_set_data(session_t *s, const unsigned char *data, size_t data_len)
{
	unsigned char *tmp;

	if (!s)
		return 0;

	if (data_len == 0) {
		free(s->data);
		s->data = NULL;
		s->data_len = 0;
		return 1;
	}

	tmp = (unsigned char *)realloc(s->data, data_len);

	if (tmp == NULL)
	{
		return 0; /* Reallocation failed; preserve the original data */
	}
	s->data = tmp;

	memcpy(s->data, data, data_len);
	s->data_len = data_len;
	return 1;
}

void session_destroy(session_t *s)
{
	if (!s)
		return;

	free(s->id);

	free(s->data);
	free(s);
}
