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

    // socket() creates a communication endpoint (IPv4, TCP)
    // Returns a file descriptor or -1 on error
    sock = socket(AF_INET, SOCK_STREAM, 0);
    
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT); // Convert port number to network byte order
    
    // inet_pton() converts the IP address from text to binary format
    inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr);

    // connect() attempts to establish a connection to the server
    // Returns 0 on success, -1 on failure
    if (connect(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        return NULL;

    // send() transmits the data to the server socket
    send(sock, message, strlen(message), 0);
    
    // read() receives the Echo (processed) response from the server
    read(sock, buffer, 4096);
    printf("Client received: %s\n", buffer);

    // close() terminates the connection and releases the descriptor
    close(sock);
    return NULL;
}

int main()
{
    pthread_t threads[NUM_CLIENTS];

    // Simulating multiple concurrent clients using POSIX Threads
    for (int i = 0; i < NUM_CLIENTS; i++)
    {
        // pthread_create() spawns a new thread to execute client_task
        pthread_create(&threads[i], NULL, client_task, NULL);
    }

    // pthread_join() blocks the main thread until all client threads finish
    for (int i = 0; i < NUM_CLIENTS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    return 0;
}