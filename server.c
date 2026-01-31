#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>
#include <ctype.h>

#define PORT 8080
#define BUFFER_SIZE 4096

int client_count = 0;
pthread_mutex_t count_mutex = PTHREAD_MUTEX_INITIALIZER;

void *handle_client(void *socket_desc)
{
    int sock = *(int *)socket_desc;
    free(socket_desc);
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;

    // Critical Section: Incrementing the global client counter
    pthread_mutex_lock(&count_mutex);
    client_count++;
    printf("Client connected. Total: %d\n", client_count);
    pthread_mutex_unlock(&count_mutex);

    // recv() returns number of bytes received, 0 if client closed, -1 on error
    while ((bytes_read = recv(sock, buffer, BUFFER_SIZE, 0)) > 0)
    {
        // Uppercase processing
        for (int i = 0; i < bytes_read; i++)
        {
            buffer[i] = toupper((unsigned char)buffer[i]);
        }

        // Loop to handle partial send operations as required by ex4
        ssize_t total_sent = 0;
        while (total_sent < bytes_read)
        {
            ssize_t sent = send(sock, buffer + total_sent, bytes_read - total_sent, 0);
            if (sent <= 0)
                break; // Error or socket closed
            total_sent += sent;
        }
    }

    // Critical Section: Decrementing the global client counter
    pthread_mutex_lock(&count_mutex);
    client_count--;
    printf("Client disconnected. Total: %d\n", client_count);
    pthread_mutex_unlock(&count_mutex);

    close(sock); // Closing the client socket descriptor
    return NULL;
}

int main()
{
    int server_fd, *new_sock;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    // socket() creates the endpoint: AF_INET (IPv4), SOCK_STREAM (TCP)
    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    // SO_REUSEADDR allows immediate restart of the server on the same port
    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // bind() associates the socket with the local address and port
    bind(server_fd, (struct sockaddr *)&address, sizeof(address));

    // listen() marks the socket as passive to accept incoming connections
    listen(server_fd, 10);

    while (1)
    {
        // accept() extracts the first connection request from the queue
        int client_fd = accept(server_fd, (struct sockaddr *)&address, (socklen_t *)&addrlen);

        pthread_t thread_id;
        new_sock = malloc(sizeof(int));
        *new_sock = client_fd;

        // Creating a new thread for each client to achieve concurrency
        pthread_create(&thread_id, NULL, handle_client, (void *)new_sock);

        // Detach thread to automatically reclaim resources when it finishes
        pthread_detach(thread_id);
    }

    return 0;
}