#include "files.h"
#include "request.h"
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>

static int is_safe_path(const char *path);
static int build_file_path(const char *root, const char *path, char *out, size_t out_size);
static int open_regular_file(const char *full_path, off_t *size);
static const char *content_type(const char *path);
static int stream_file(int file_fd, int client_fd);

int send_file_response(int client_fd, const char *document_root, const char *path){
    char full_path[512];
    char header[256];
    off_t size;
    int file_fd;
    int len;

    if (!is_safe_path(path)){
        return send_error_response(client_fd, 400);
    }
    if (build_file_path(document_root, path, full_path, sizeof(full_path)) < 0){
        return send_error_response(client_fd, 404);
    }

    file_fd = open_regular_file(full_path, &size);
    if (file_fd < 0) {
        return send_error_response(client_fd, 404);
    }

    len = snprintf(header, sizeof(header),
                   "HTTP/1.0 200 OK\r\n"
                   "Content-Type: %s\r\n"
                   "Content-Length: %lld\r\n"
                   "Connection: close\r\n"
                   "\r\n",
                   content_type(path), (long long)size);

    if (len < 0 || (size_t)len >= sizeof(header)){
        close(file_fd);
        return send_error_response(client_fd, 404);
    }
    if (write(client_fd, header, len) < 0){
        close(file_fd);
        return -1;
    }

    if (stream_file(file_fd, client_fd) < 0){
        close(file_fd);
        return -1;
    }

    close(file_fd);
    return 0;
}

static int is_safe_path(const char *path){
    if (path == NULL || path[0] != '/'){
        return 0;
    }
    if (strstr(path, "..") != NULL){
        return 0;
    }
    if (strchr(path + 1, '/') != NULL){
        return 0;
    }
    return 1;
}

static int build_file_path(const char *root, const char *path, char *out, size_t out_size){
    const char *name = path;
    int n;

    if (strcmp(path, "/") == 0){
        name = "/index.html";
    }

    n = snprintf(out, out_size, "%s%s", root, name);

    if (n < 0 || (size_t)n >= out_size){
        return -1;
    }
    return 0;
}

static int open_regular_file(const char *full_path, off_t *size){
    struct stat st;
    int fd = open(full_path, O_RDONLY);

    if (fd < 0){
        return -1;
    }
    if (fstat(fd, &st) < 0 || !S_ISREG(st.st_mode)){
        close(fd);
        return -1;
    }
    *size = st.st_size;
    return fd;
}

static const char *content_type(const char *path){
    const char *dot = strrchr(path, '.');

    if (strcmp(path, "/") == 0) {
        return "text/html";
    }
    if (dot != NULL && strcmp(dot, ".html") == 0){
        return "text/html";
    }
    if (dot != NULL && strcmp(dot, ".txt") == 0){
        return "text/plain";
    }
    return "application/octet-stream";
}

static int stream_file(int file_fd, int client_fd){
    char buf[4096];
    ssize_t n;

    while ((n = read(file_fd, buf, sizeof(buf))) > 0){
        ssize_t sent = 0;
        while (sent < n){
            ssize_t w = write(client_fd, buf + sent, n - sent);
            if (w < 0){
                return -1;
            }
            sent += w;
        }
    }
    if (n < 0){
        return -1;
    }
    return 0;
}
