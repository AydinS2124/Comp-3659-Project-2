#ifndef REQUEST_H
#define REQUEST_H

#include <stddef.h>

/* WIP convention: 0 = success, 400/405 = request error, -1 = I/O failure. */
int parse_request_line(int client_fd, char *path, size_t path_size);
int send_error_response(int client_fd, int status);

#endif
