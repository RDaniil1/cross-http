#include "socket_utils.h"

#include <stdio.h>
#include <stdlib.h>

#ifdef __linux__
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <unistd.h>
#elif _WIN32
    #include <winsock2.h>
    #include <ws2tcpip.h>
#endif

int init_socket() {
    int server_fd;
    #ifdef __linux__
        server_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (server_fd < 0) {
            perror("Socket failed");
            exit(1);
        }
        int optval = 1;
        setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval));
    #elif _WIN32
        WSADATA wsaData;
        if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
            perror("WSAStartup failed");
            exit(1);
        }
        server_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (server_fd == INVALID_SOCKET) {
            perror("Socket creation failed");
            WSACleanup();
            exit(1);
        }
    #endif
    return server_fd;
}

void close_socket(int socket_fd) {
    #ifdef __linux__
        close(socket_fd);
    #elif _WIN32
        closesocket(socket_fd);
    #endif
}

void cleanup_socket() {
    #ifdef _WIN32
        WSACleanup();
    #endif
}
