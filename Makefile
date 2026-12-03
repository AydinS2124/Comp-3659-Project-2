CC = gcc
CFLAGS = -Wall -Wextra -g -std=gnu11

# The real server: every .c file in src/
SRC = $(wildcard src/*.c)

server: $(SRC)
	   $(CC) $(CFLAGS) -o server $(SRC)

# listener tests (build only main.c, listener.c and the test stub) 
TEST_BIN = tests/bin
LISTENER_SRC = src/main.c src/listener.c

$(TEST_BIN)/listener_server: $(LISTENER_SRC) src/listener.h tests/stubs/request_stub.c
	   mkdir -p $(TEST_BIN)
	   $(CC) $(CFLAGS) -Itests/stubs -o $@ $(LISTENER_SRC) tests/stubs/request_stub.c

test-args: $(TEST_BIN)/listener_server
	   bash tests/test_port_args.sh $(TEST_BIN)/listener_server

test-listener: $(TEST_BIN)/listener_server
	   bash tests/test_listener.sh $(TEST_BIN)/listener_server

clean:
	   rm -f server
	   rm -rf $(TEST_BIN)

.PHONY: test-args test-listener clean
