CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror

wish: wish.c
	$(CC) $(CFLAGS) -o $@ $<

.PHONY: test clean
test: wish
	python3 testit.py

clean:
	rm -f wish
