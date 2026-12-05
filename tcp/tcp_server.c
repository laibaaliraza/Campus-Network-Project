
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 5000
#define BUFFER_SIZE 1024

void *handle_client(void *arg)
{
    int client_socket = *(int *)arg;
    free(arg);

    struct sockaddr_in address;
    socklen_t length = sizeof(address);

    getpeername(client_socket, (struct sockaddr *)&address, &length);

    printf("Client connected: %s:%d\n",
           inet_ntoa(address.sin_addr),
           ntohs(address.sin_port));

    char buffer[BUFFER_SIZE];
    char response[BUFFER_SIZE];
    memset(buffer, 0, sizeof(buffer));
    memset(response, 0, sizeof(response));

    int received = 0;
    int total = 0;

    while (total < BUFFER_SIZE - 1) {
        received = recv(client_socket, buffer + total,
                        BUFFER_SIZE - 1 - total, 0);

        if (received <= 0)
            break;

        total += received;

        if (memchr(buffer, '\n', total) != NULL)
            break;
    }

    if (total > 0) {
        buffer[strcspn(buffer, "\r\n")] = '\0';

        char *command = strtok(buffer, " ");
        char *argument = strtok(NULL, "");

        if (command == NULL) {
            snprintf(response, sizeof(response), "ERROR: Empty request\n");
        }
        else if (strcmp(command, "ECHO") == 0 && argument != NULL) {
            snprintf(response, sizeof(response), "%s\n", argument);
        }
        else if (strcmp(command, "TIME") == 0) {
            time_t now = time(NULL);
            struct tm *t = localtime(&now);
            strftime(response, sizeof(response),
                     "Server time: %Y-%m-%d %H:%M:%S\n", t);
        }
        else if (strcmp(command, "COUNT") == 0 && argument != NULL) {
            snprintf(response, sizeof(response),
                     "Character count: %zu\n", strlen(argument));
        }
        else if (strcmp(command, "UPPER") == 0 && argument != NULL) {
            for (int i = 0; argument[i] != '\0'; i++)
                argument[i] = toupper((unsigned char)argument[i]);

            snprintf(response, sizeof(response), "%s\n", argument);
        }
        else {
            snprintf(response, sizeof(response),
                     "ERROR: Unsupported or malformed request\n");
        }

        send(client_socket, response, strlen(response), 0);
        printf("Response sent to %s:%d\n",
               inet_ntoa(address.sin_addr), ntohs(address.sin_port));
    }

    close(client_socket);
    printf("Client disconnected.\n");

    return NULL;
}

int main()
{
    int server_socket;
    struct sockaddr_in server_address;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket < 0) {
        perror("Socket creation failed");
        return 1;
    }

    int option = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR,
               &option, sizeof(option));

    memset(&server_address, 0, sizeof(server_address));

    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_address,
             sizeof(server_address)) < 0) {
        perror("Bind failed");
        close(server_socket);
        return 1;
    }

    if (listen(server_socket, 10) < 0) {
        perror("Listen failed");
        close(server_socket);
        return 1;
    }

    printf("TCP Server running on port %d...\n", PORT);

    while (1) {
        struct sockaddr_in client_address;
        socklen_t client_length = sizeof(client_address);

        int *client_socket = malloc(sizeof(int));

        if (client_socket == NULL)
            continue;

        *client_socket = accept(server_socket,
                 (struct sockaddr *)&client_address, &client_length);

        if (*client_socket < 0) {
            perror("Accept failed");
            free(client_socket);
            continue;
        }

        pthread_t thread;

        if (pthread_create(&thread, NULL, handle_client,
                           client_socket) != 0) {
            perror("Thread creation failed");
            close(*client_socket);
            free(client_socket);
            continue;
        }

        pthread_detach(thread);
    }

    close(server_socket);
    return 0;
}
