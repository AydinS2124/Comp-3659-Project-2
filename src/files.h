#ifndef FILES_H
#define FILES_H
#include <sys/types.h>

int send_file_response(int client_fd, const char *document_root, const char *path);

#endif