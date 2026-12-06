CC ?= cc
CFLAGS ?= -std=c99 -O2 -Wall -Wextra -pedantic

linked_list: linked_list.c
	$(CC) $(CFLAGS) -o $@ linked_list.c

test: tests/test_linked_list linked_list
	./tests/test_linked_list
	./tests/menu_test.sh ./linked_list

tests/test_linked_list: tests/test_linked_list.c linked_list.c
	$(CC) $(CFLAGS) -o $@ tests/test_linked_list.c

clean:
	rm -f linked_list linked_list.exe tests/test_linked_list

.PHONY: test clean
