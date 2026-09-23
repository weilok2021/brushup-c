#include "queue.h"
#include <stdlib.h>

/* private to list.c */
typedef struct Node node_t; 

struct Node {  
    int     value;                   /* 4 bytes, then 4 bytes of padding */
    node_t* next;                    /* 8 bytes: the slot that leads onward */
};                                   /* 16 bytes per node */

struct Queue {
    node_t* head;
    node_t* tail;
    size_t count;    
};

/* Create an empty queue. Returns the new owner handle, or NULL on failure. */
queue_t* queue_new(void) {
    queue_t* q = malloc(sizeof *q);
    if (q == NULL) { 
        return NULL; 
    }
    q->head = NULL;
    q->tail = NULL;
    q->count = 0;
    return q;
}

/* Free every node still in the queue, then the queue itself. NULL is fine. */
void queue_free(queue_t* q) {
    if (q == NULL) { 
        return; 
    }

    node_t* curr = q->head;
    node_t* rest = NULL;
    while (curr != NULL) {
        rest = curr->next;
        free(curr);
        curr = rest;
    }
    free(q);
}

/* Add v at the tail. Returns 1 on success, 0 if a node could not be allocated. */
int queue_enqueue(queue_t* q, int v) {
    node_t* node = malloc(sizeof *node);
    if (node == NULL) { 
        return 0; 
    }

    node->value = v;
    node->next = NULL;
    q->count++;
    if (q->tail == NULL) {
        q->tail = node;
        q->head = node;
        return 1;
    }
    q->tail->next = node;
    q->tail = node;
    return 1;
}

/* Remove the head value into *out. Returns 1 if a value was removed, 0 if empty. */
int queue_dequeue(queue_t* q, int* out) {
    if (q->head == NULL) {
        return 0;
    }
    // when only one node left to remove, set tail to NULL 
    if (q->head == q->tail) {
        q->tail = NULL;
    }

    *out = q->head->value;
    node_t* rest = q->head->next;
    free(q->head);
    q->head = rest;
    q->count--;
    return 1;
}

/* Copy the head value into *out without removing it. Returns 1, or 0 if empty. */
int queue_peek(const queue_t* q, int* out) {
    if (q->head == NULL) {
        return 0;
    } 
    *out = q->head->value;
    return 1;
}

/* Number of values currently in the queue. */
size_t queue_count(const queue_t* q) {
    return q->count;
}

/* Returns 1 if the queue holds no values, else 0. */
int queue_is_empty(const queue_t* q) {
    return q->count == 0 ? 1 : 0;
}
