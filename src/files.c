#include "files.h"
#include <unistd.h>
#include <stdio.h>

int send_file_response(int client_fd, const char *document_root, const char *path){

}

static int is_safe_path(const char *path){
    if (path == NULL || path[0] != '/') {
        return 0;
    }
    if (strstr(path, "..") != NULL) {
        return 0;
    }
    if (strchr(path + 1, '/') != NULL) {
        return 0;
    }
    return 1;
}

static int build_file_path(const char *root, const char *path, char *out, size_t out_size){
    const char *name = path;
    int n;

    if (strcmp(path, "/") == 0) {
        name = "/index.html";
    }

    n = snprintf(out, out_size, "%s%s", root, name);

    if (n < 0 || (size_t)n >= out_size) {
        return -1;
    }
    return 0;
}

static int open_regular_file(const char *full_path, off_t *size){

}

static const char *content_type(const char *path){
    const char *dot = strrchr(path, '.');

    if (strcmp(path, "/") == 0) {
        return "text/html";
    }
    if (dot != NULL && strcmp(dot, ".html") == 0) {
        return "text/html";
    }
    if (dot != NULL && strcmp(dot, ".txt") == 0) {
        return "text/plain";
    }
    return "application/octet-stream";
}

static int stream_file(int file_fd, int client_fd){
}
