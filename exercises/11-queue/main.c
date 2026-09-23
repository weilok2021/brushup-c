#include "queue.h"
#include <stdio.h>

static void drain(queue_t* q, const char* label) {
    int v;
    printf("%s", label);
    while (queue_dequeue(q, &v)) {
        printf(" %d", v);
    }
    printf("\n");
}

int main(void) {
    queue_t* q = queue_new();
    if (q == NULL) {
        return 1;
    }

    if (queue_enqueue(q, 10) == 0) {
        queue_free(q);
        return 1;
    }
    if (queue_enqueue(q, 20) == 0) {
        queue_free(q);
        return 1;
    }
    if (queue_enqueue(q, 30) == 0) {
        queue_free(q);
        return 1;
    }

    int front;
    if (queue_peek(q, &front)) {
        printf("peek: %d\n", front);
    }
    printf("count: %zu\n", queue_count(q));
    drain(q, "first:");
    printf("empty: %s\n", queue_is_empty(q) ? "yes" : "no");

    /* second round: enqueue into a queue that dequeue emptied */
    if (queue_enqueue(q, 40) == 0) {
        queue_free(q);
        return 1;
    }
    if (queue_enqueue(q, 50) == 0) {
        queue_free(q);
        return 1;
    }
    printf("count: %zu\n", queue_count(q));
    drain(q, "second:");
    printf("empty: %s\n", queue_is_empty(q) ? "yes" : "no");

    queue_free(q);
    return 0;
}
