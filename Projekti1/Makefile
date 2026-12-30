CC = gcc
CFLAGS = -Wall -Werror

reverse: reverse.c
	$(CC) $(CFLAGS) -o $@ $<

.PHONY: test clean
test: reverse
	python3 testit.py

clean:
	rm -f reverse
