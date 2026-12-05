#ifndef REQUEST_H
#define REQUEST_H

#include <stddef.h>

int parse_request_line(int client_fd, char *path, size_t path_size);
int send_error_response(int client_fd, int status);
int write_all (int client_fd, const char *data, size_t length);
int send_error_response(int client_fd, int status);
int handle_client (int client_fd, const char *document_root);

#endif