
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <errno.h>

#define PORT 5001
#define BUFFER_SIZE 1024

int main()
{
    int sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock < 0) {
        perror("Socket failed");
        return 1;
    }

    struct sockaddr_in server, local;

    memset(&server, 0, sizeof(server));

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    struct timeval timeout;
    timeout.tv_sec = 2;
    timeout.tv_usec = 0;

    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO,
               &timeout, sizeof(timeout));

    for (int i = 1; i <= 5; i++) {
        char message[BUFFER_SIZE];
        char response[BUFFER_SIZE];

        snprintf(message, sizeof(message),
                 "%d|Hello from UDP client %d", i, i);

        printf("\nSending: %s\n", message);

        sendto(sock, message, strlen(message), 0,
               (struct sockaddr *)&server, sizeof(server));

        socklen_t length = sizeof(server);

        int n = recvfrom(sock, response, BUFFER_SIZE - 1, 0,
                         (struct sockaddr *)&server, &length);

        if (n < 0) {
            if (errno == EAGAIN || errno == EWOULDBLOCK)
                printf("Timeout: No response received for sequence %d.\n", i);
            else
                perror("Receive failed");
        }
        else {
            response[n] = '\0';

            printf("Server response: %s\n", response);
        }

        sleep(1);
    }

    socklen_t local_length = sizeof(local);

    if (getsockname(sock, (struct sockaddr *)&local, &local_length) == 0) {
        printf("\nClient address: %s:%d\n",
               inet_ntoa(local.sin_addr), ntohs(local.sin_port));
    }

    printf("Server address: 127.0.0.1:%d\n", PORT);

    close(sock);
    return 0;
}
