#pragma once

#include <stddef.h>

typedef struct Queue queue_t;

/* Create an empty queue. Returns the new owner handle, or NULL on failure. */
queue_t* queue_new(void);

/* Free every node still in the queue, then the queue itself. NULL is fine. */
void queue_free(queue_t* q);

/* Add v at the tail. Returns 1 on success, 0 if a node could not be allocated. */
int queue_enqueue(queue_t* q, int v);

/* Remove the head value into *out. Returns 1 if a value was removed, 0 if empty. */
int queue_dequeue(queue_t* q, int* out);

/* Copy the head value into *out without removing it. Returns 1, or 0 if empty. */
int queue_peek(const queue_t* q, int* out);

/* Number of values currently in the queue. */
size_t queue_count(const queue_t* q);

/* Returns 1 if the queue holds no values, else 0. */
int queue_is_empty(const queue_t* q);