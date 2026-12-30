CC = gcc
CFLAGS = -Wall -Werror
OHJELMAT = my-cat my-grep my-zip my-unzip

.PHONY: all test clean
all: $(OHJELMAT)

test: all
	python3 testit.py

clean:
	$(RM) $(OHJELMAT)
