#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080

int main(int argc, char* argv[]) {

    int server_fd = socket(AF_INET, SOCK_STREAM, 0); // AF_INET -> Communicate on LAN (IPv4)
                                                     // SOCK_STREAM -> Use TCP
                                                     // 0 -> Protocol value for IP (header packet value)
    if (server_fd < 0) {
        perror("socket");
        return 1;
    }

    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt");
        return 1;
    }

    struct sockaddr_in address = {0};
    socklen_t address_len = sizeof(address);
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT); // host to network short (converts to big endian)
    if (bind(server_fd, (struct sockaddr*)&address, address_len) < 0) {
        perror("bind");
        return 1;
    }

    if (listen(server_fd, 3) < 0) { // Maximum of 3 connections queued
        perror("listen");
        return 1;
    }

    printf("Waiting for new connectiongs...\n");
    int new_socket = accept(server_fd, (struct sockaddr*)&address, &address_len);
    if (new_socket < 0) {
        perror("accept");
        return 1;
    }

    printf("New connection!\n");

    while (1) {

        char request_buffer[1024];
        ssize_t num_bytes = read(new_socket, request_buffer, 1024-1);
        if (num_bytes < 0) {
            perror("read");
            return 1;
        }

        if (num_bytes == 0) {
            printf("Client disconnect\n");
            break;
        }

        request_buffer[num_bytes] = '\0';
        printf("%ld bytes received.\n", num_bytes);
        printf("%s", request_buffer);

        send(new_socket, request_buffer, strlen(request_buffer), 0);
        printf("Response sent.\n");

    }

    close(new_socket);

    close(server_fd);

    return 0;

}