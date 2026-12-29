CC = gcc
CFLAGS = -Wall -Wextra -g
LDFLAGS = -lcunit

SRCS = heap.c
HEADERS = gc.h gc_internal.h

TEST_BIN = heap_tests

.PHONY: all test memtest clean

all: $(TEST_BIN)

$(TEST_BIN): heap_tests.c $(SRCS) $(HEADERS)
	$(CC) $(CFLAGS) heap_tests.c $(SRCS) -o $(TEST_BIN) $(LDFLAGS)

test: $(TEST_BIN)
	./$(TEST_BIN)

memtest: $(TEST_BIN)
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(TEST_BIN)

clean:
	rm -f $(TEST_BIN) *.o