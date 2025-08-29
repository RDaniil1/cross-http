#include "http_utils.h"
#include "mime_types.h"
#include "socket_utils.h"

#include <string.h>
#include <stdlib.h>

#ifdef __linux__
    #include <sys/socket.h>
#elif _WIN32
    #include <winsock2.h>
#endif

long get_file_size(FILE* file) {
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    rewind(file);
    return file_size;
}

int handle_client(int client_fd) {
    const char* RESPONSE_400 = "HTTP/1.1 400 Bad Request\r\n\r\n";
    const char* RESPONSE_404 = "HTTP/1.1 404 Not Found\r\n\r\nFile not found";

    char request_line[BUFFER_SIZE];
    int bytes_received = recv(client_fd, request_line, BUFFER_SIZE - 1, 0);
    if (bytes_received <= 0) {
        close_socket(client_fd);
        return -1;
    }
    request_line[bytes_received] = '\0';

    const char* path_start = strstr(request_line, "GET ");
    if (!path_start) {
        send(client_fd, RESPONSE_400, strlen(RESPONSE_400), 0);
        close_socket(client_fd);
        return -1;
    }

    path_start += 5;
    const char* path_end = strstr(path_start, " ");
    if (!path_end) {
        send(client_fd, RESPONSE_400, strlen(RESPONSE_400), 0);
        close_socket(client_fd);
        return -1;
    }

    char path[MAX_PATH_LENGTH];
    size_t path_len = path_end - path_start;
    if (path_len >= MAX_PATH_LENGTH)
        path_len = MAX_PATH_LENGTH - 1;
    strncpy(path, path_start, path_len);
    path[path_len] = '\0';

    FILE* file = fopen(path, "rb");
    if (!file) {
        send(client_fd, RESPONSE_404, strlen(RESPONSE_404), 0);
        close_socket(client_fd);
        return -1;
    }

    long file_size = get_file_size(file);
    const char* content_type = get_content_type(path);
    char header[256];
    sprintf(header,
            "HTTP/1.1 200 OK\r\n"
            "Content-Type: %s\r\n"
            "Content-Length: %ld\r\n"
            "\r\n",
            content_type, file_size);
    send(client_fd, header, strlen(header), 0);

    char chunk[CHUNK_SIZE];
    size_t bytes_read;
    while ((bytes_read = fread(chunk, 1, CHUNK_SIZE, file)) > 0) {
        send(client_fd, chunk, bytes_read, 0);
    }

    fclose(file);
    close_socket(client_fd);
    return 0;
}
