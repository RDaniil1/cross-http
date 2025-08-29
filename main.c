#include "socket_utils.h"
#include "http_utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef __linux__
    #include <netinet/in.h>
#elif _WIN32 
    #include <ws2tcpip.h>
#endif

#define PORT 8080

int main(int argc, char** argv) {
    int server_fd = init_socket();
    if (server_fd < 0) {
        return -1;
    }

    struct sockaddr_in address;
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        cleanup_socket();
        exit(1);
    }

    if (listen(server_fd, SOMAXCONN) < 0) {
        perror("Listen failed");
        cleanup_socket();
        exit(1);
    }

    printf("Listening on port %d\n", PORT);

    int client_fd;
    socklen_t addrlen = sizeof(address);
    while (1) {
        client_fd = accept(server_fd, (struct sockaddr*)&address, &addrlen);
        if (client_fd < 0) {
            close_socket(client_fd);
            continue;
        }
        handle_client(client_fd);
    }

    cleanup_socket();
    return 0;
}
