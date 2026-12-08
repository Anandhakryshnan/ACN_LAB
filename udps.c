#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/time.h>

typedef struct {
    int seq_num;
    int is_ack;
    char data[64];
} Packet;

int main() {
    int sock_fd, port, timeout_sec, max_retries;
    struct sockaddr_in receiver_addr;
    socklen_t addr_len = sizeof(receiver_addr);
    Packet frame;

    printf("Enter receiver port number: ");
    scanf("%d", &port);

    printf("Enter sequence number (0 or 1): ");
    scanf("%d", &frame.seq_num);

    printf("Enter timeout in seconds: ");
    scanf("%d", &timeout_sec);

    printf("Enter max retries: ");
    scanf("%d", &max_retries);

    printf("Enter message to send: ");
    scanf(" %63[^\n]", frame.data);
    frame.is_ack = 0;

    sock_fd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock_fd < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct timeval tv;
    tv.tv_sec = timeout_sec;
    tv.tv_usec = 0;
    if (setsockopt(sock_fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) < 0) {
        perror("setsockopt failed");
        close(sock_fd);
        exit(EXIT_FAILURE);
    }

    memset(&receiver_addr, 0, sizeof(receiver_addr));
    receiver_addr.sin_family = AF_INET;
    receiver_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    receiver_addr.sin_port = htons(port);

    int attempt = 0;
    int ack_received = 0;

    while (attempt < max_retries && !ack_received) {
        attempt++;
        printf("[Attempt %d] Sending frame (Seq=%d): \"%s\"\n",
               attempt, frame.seq_num, frame.data);

        sendto(sock_fd, &frame, sizeof(frame), 0,
               (struct sockaddr *)&receiver_addr, addr_len);

        Packet ack_pkt;
        int n = recvfrom(sock_fd, &ack_pkt, sizeof(ack_pkt), 0,
                         (struct sockaddr *)&receiver_addr, &addr_len);

        if (n < 0) {
            printf("[Timeout] No ACK received within %ds. Retransmitting...\n\n", timeout_sec);
        } else if (ack_pkt.is_ack == 1 && ack_pkt.seq_num == frame.seq_num) {
            printf("[Success] Prompt ACK received for Seq=%d!\n", ack_pkt.seq_num);
            ack_received = 1;
        }
    }

    if (!ack_received) {
        printf("[Failed] Max retries reached without ACK.\n");
    }

    close(sock_fd);
    return 0;
}
