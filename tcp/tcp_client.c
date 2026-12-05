
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 5000
#define BUFFER_SIZE 1024

int main(int argc, char *argv[])
{
    if (argc < 2) {
        printf("Usage: ./tcp_client \"COMMAND message\"\n");
        return 1;
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0) {
        perror("Socket failed");
        return 1;
    }

    struct sockaddr_in server;

    memset(&server, 0, sizeof(server));

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connection failed");
        close(sock);
        return 1;
    }

    char request[BUFFER_SIZE];
    char response[BUFFER_SIZE];

    snprintf(request, sizeof(request), "%s\n", argv[1]);

    send(sock, request, strlen(request), 0);
    shutdown(sock, SHUT_WR);

    memset(response, 0, sizeof(response));

    int n;
    while ((n = recv(sock, response, sizeof(response) - 1, 0)) > 0) {
        response[n] = '\0';
        printf("%s", response);
    }

    close(sock);
    return 0;
}
