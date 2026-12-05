
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 5001
#define BUFFER_SIZE 1024

int main()
{
    int sock;
    char buffer[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);

    // Create UDP socket
    sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock < 0) {
        perror("Socket creation failed");
        return 1;
    }

    memset(&server, 0, sizeof(server));

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind socket
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Bind failed");
        close(sock);
        return 1;
    }

    printf("UDP Server running on port %d...\n", PORT);

    int sequence = 0;

    while (1) {

        memset(buffer, 0, sizeof(buffer));

        int bytes = recvfrom(
            sock,
            buffer,
            sizeof(buffer) - 1,
            0,
            (struct sockaddr *)&client,
            &client_len
        );

        if (bytes < 0) {
            perror("Receive failed");
            continue;
        }

        buffer[bytes] = '\0';

        printf("\nMessage received: %s\n", buffer);

        // Create ACK without exceeding response buffer
        snprintf(
            response,
            sizeof(response),
            "ACK|%d|Received: %.990s",
            ++sequence,
            buffer
        );

        // Send acknowledgment
        if (sendto(
            sock,
            response,
            strlen(response),
            0,
            (struct sockaddr *)&client,
            client_len
        ) < 0) {
            perror("Send failed");
        } else {
            printf("ACK sent: %s\n", response);
        }
    }

    close(sock);
    return 0;
}

