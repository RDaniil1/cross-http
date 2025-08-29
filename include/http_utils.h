#ifndef HTTP_UTILS_H
#define HTTP_UTILS_H

#include <stdio.h>

#define BUFFER_SIZE 4096
#define CHUNK_SIZE 8192
#define MAX_PATH_LENGTH 1024

long get_file_size(FILE* file);
int handle_client(int client_fd);

#endif // HTTP_UTILS_H
