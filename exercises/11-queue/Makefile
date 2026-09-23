CC     = gcc
CFLAGS = -std=gnu11 -Wall -Wextra -g
SAN    = -fsanitize=address,undefined
SRC    = main.c queue.c

queue: $(SRC) queue.h
	$(CC) $(CFLAGS) $(SAN) -o queue $(SRC)

queue-plain: $(SRC) queue.h
	$(CC) $(CFLAGS) -o queue-plain $(SRC)

.PHONY: check clean
check: queue-plain
	valgrind --leak-check=full --error-exitcode=1 ./queue-plain
clean:
	rm -f queue queue-plain