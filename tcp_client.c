#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sock_fd, port, num;
    struct sockaddr_in server_addr;

    printf("Enter server port number: ");
    scanf("%d", &port);

    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(port);

    if (connect(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        close(sock_fd);
        exit(EXIT_FAILURE);
    }

    printf("Enter an integer to send: ");
    scanf("%d", &num);

    int net_num = htonl(num);
    send(sock_fd, &net_num, sizeof(net_num), 0);

    int net_reply = 0;
    if (recv(sock_fd, &net_reply, sizeof(net_reply), 0) > 0) {
        printf("Server reply (square): %d\n", ntohl(net_reply));
    }

    close(sock_fd);
    return 0;
}
