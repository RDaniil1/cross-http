#ifndef SOCKET_UTILS_H
#define SOCKET_UTILS_H

int init_socket();
void close_socket(int socket_fd);
void cleanup_socket();

#endif // SOCKET_UTILS_H
