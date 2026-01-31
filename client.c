#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define SERVER_IP "127.0.0.1"
#define NUM_CLIENTS 5

void *client_task(void *arg)
{
    int sock = 0;
    struct sockaddr_in serv_addr;
    char *message = "hello from client";
    char buffer[4096] = {0};

    sock = socket(AF_INET, SOCK_STREAM, 0);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        return NULL;

    send(sock, message, strlen(message), 0);
    read(sock, buffer, 4096);
    printf("Client received: %s\n", buffer);

    close(sock);
    return NULL;
}

int main()
{
    pthread_t threads[NUM_CLIENTS];

    for (int i = 0; i < NUM_CLIENTS; i++)
    {
        pthread_create(&threads[i], NULL, client_task, NULL);
    }

    for (int i = 0; i < NUM_CLIENTS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    return 0;
}