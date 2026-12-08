#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

typedef struct {
    int seq_num;
    int is_ack;
    char data[64];
} Packet;

int main() {
    int sock_fd, port, simulate_drop;
    struct sockaddr_in server_addr, sender_addr;
    socklen_t addr_len = sizeof(sender_addr);

    printf("Enter port number to listen on: ");
    scanf("%d", &port);

    printf("Simulate missed first ACK? (1 = Yes, 0 = No): ");
    scanf("%d", &simulate_drop);

    sock_fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(port);

    if (bind(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(sock_fd);
        exit(EXIT_FAILURE);
    }

    printf("UDP Receiver listening on 127.0.0.1:%d...\n", port);

    int packets_seen = 0;
    while (1) {
        Packet frame;
        int n = recvfrom(sock_fd, &frame, sizeof(frame), 0,
                         (struct sockaddr *)&sender_addr, &addr_len);
        if (n > 0 && frame.is_ack == 0) {
            packets_seen++;
            printf("Received frame (Seq=%d): \"%s\"\n", frame.seq_num, frame.data);

            if (simulate_drop == 1 && packets_seen == 1) {
                printf(" -> Simulating missed/dropped ACK!\n");
                continue;
            }

            Packet ack;
            ack.seq_num = frame.seq_num;
            ack.is_ack = 1;
            strcpy(ack.data, "ACK");

            sendto(sock_fd, &ack, sizeof(ack), 0,
                   (struct sockaddr *)&sender_addr, addr_len);
            printf(" -> Sent ACK for Seq=%d\n", ack.seq_num);
            break;
        }
    }

    close(sock_fd);
    return 0;
}
