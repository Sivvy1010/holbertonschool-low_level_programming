#include <stdlib.h>
#include <string.h>
#include "store.h"

void store_init(store_t *st)
{
	if (st)
		st->head = NULL;
}

static node_t *node_create(session_t *s)
{
	node_t *n = (node_t *)malloc(sizeof(*n));
	if (!n)
		return NULL;
	n->sess = s;
	n->next = NULL;
	return n;
}

int store_add(store_t *st, session_t *s)
{
	node_t *n, *cur;

    if (!s)
        return 0;

    if (!st || !s->id)
    {
        session_destroy(s); /* Destroy session because insertion isn't possible */
        return 0;
    }
	cur = st->head;
	while (cur) {
		if (cur->sess && cur->sess->id && strcmp(cur->sess->id, s->id) == 0)
		{
			session_destroy(s); /* Destroy the new session because its ID already exists */
			return 0;
		}
		cur = cur->next;
	}

	n = node_create(s);
	if (!n) {
		session_destroy(s); /* No node was created, so destroy the session */
		return 0;
	}

	n->next = st->head;
	st->head = n;
	return 1;
}

session_t *store_get(store_t *st, const char *id)
{
	node_t *cur;

	if (!st || !id)
		return NULL;

	cur = st->head;
	while (cur) {
		if (cur->sess && cur->sess->id && strcmp(cur->sess->id, id) == 0)
			return cur->sess;
		cur = cur->next;
	}
	return NULL;
}

int store_delete(store_t *st, const char *id, session_t **out)
{
	node_t *cur, *prev;
	
	/* Initialise the output pointer to NULL.
 	* It will only receive a session pointer if a matching session is found.
 	* This prevents the caller from accidentally using an old or invalid pointer.
 	*/
	if (out)
    	*out = NULL;

	if (!st || !id)
		return 0;

	prev = NULL;
	cur = st->head;

	while (cur) {
		if (cur->sess && cur->sess->id && strcmp(cur->sess->id, id) == 0) {
			if (prev)
				prev->next = cur->next;
			else
				st->head = cur->next;
			/*
 			* If the caller supplied an 'out' pointer, give the session
 			* pointer back to the caller. The caller now takes ownership
 			* of the session, so we must not destroy it here.
 			*
 			* If 'out' is NULL, the caller does not want the session
 			* returned, so destroy it and release its allocated memory.
 			*/
			if (out)
    			*out = cur->sess;
			else
    			session_destroy(cur->sess);

			/* The node is no longer needed in the linked list, so free it. */
			free(cur);
			return 1;
		}
		prev = cur;
		cur = cur->next;
	}

	return 0;
}

void store_destroy(store_t *st)
{
	node_t *cur, *next;

	if (!st)
		return;

	cur = st->head;
	while (cur) {
		next = cur->next;

		session_destroy(cur->sess);

		free(cur);

		cur = next;
	}
	st->head = NULL;
}
