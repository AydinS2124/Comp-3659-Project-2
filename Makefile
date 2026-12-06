CC = gcc
CFLAGS = -Wall -Wextra -g -std=gnu11
SRC = $(wildcard src/*.c)

server: $(SRC)
	$(CC) $(CFLAGS) -o server $(SRC)

test-args: server
	bash tests/test_port_args.sh ./server

test-listener: server
	bash tests/test_listener.sh ./server

clean:
	rm -f server

.PHONY: test-args test-listener clean
