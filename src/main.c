#include <stdio.h>
#include <stdlib.h>
#include "listener.h"

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "usage: %s <port>\n", argv[0]);
        return 1;
    }

    char *end;
    long port = strtol(argv[1], &end, 10);

    if (*end != '\0' || port < 1024 || port > 65535) {
        fprintf(stderr, "error: port must be a number from 1024 to 65535\n");
        return 1;
    }

    if (run_server((int)port) < 0) {
        return 1;
    }
    return 0;
}
