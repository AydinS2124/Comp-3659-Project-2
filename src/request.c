#include "request.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

/* WIP: basic parser; complete-line and multiple-read handling pending. */
int parse_request_line(int client_fd, char *path, size_t path_size)
{
    char buffer[4096];
    char temp_path[4096];
    ssize_t bytes_read;
    char method[16];
    char version[16];
    int http_req_no = 0;

    bytes_read = read(client_fd, buffer, sizeof(buffer) - 1);
    if (bytes_read <= 0) {
        if (bytes_read < 0)
            perror("read");
        return -1;
    }

    buffer[bytes_read] = '\0';
    http_req_no = sscanf(buffer, "%15s %4095s %15s", method, temp_path, version);
    if (http_req_no < 3)
        return 400;
    if (strcmp("GET", method) != 0)
        return 405;
    if (strcmp("HTTP/1.0", version) != 0 && strcmp("HTTP/1.1", version) != 0)
        return 400;
    if (temp_path[0] != '/')
        return 400;
    if (path == NULL || strlen(temp_path) >= path_size)
        return 400;

    strcpy(path, temp_path);
    return 0;
}

/* does not send an HTTP response in this version. */
int send_error_response(int client_fd, int status)
{
    (void)client_fd;
    (void)status;
    errno = ENOSYS;
    return -1;
}
