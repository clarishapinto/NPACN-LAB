#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <netinet/in.h>

#define PORT 3388
#define MAX 1024

int main() {
    int sockfd, clientfd;
    struct sockaddr_in serveraddr, clientaddr;
    socklen_t len = sizeof(clientaddr);
    char buffer[MAX];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd < 0) { perror("Socket creation failed"); exit(1); }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);
    serveraddr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr*)&serveraddr, sizeof(serveraddr));
    listen(sockfd, 5);

    printf("Server waiting for client...\n");
    clientfd = accept(sockfd, (struct sockaddr*)&clientaddr, &len);
    printf("Client connected.\n");

    // Fork for full duplex
    pid_t pid = fork();
    if(pid < 0){ perror("Fork failed"); exit(1); }

    if(pid == 0) { // Child: handle reading from client
        printf("Child Process PID=%d PPID=%d (Reading from client)\n", getpid(), getppid());
        while(1){
            memset(buffer,0,MAX);
            int n = read(clientfd, buffer, MAX);
            if(n <= 0) break;
            printf("Client: %s\n", buffer);
        }
        printf("Client disconnected.\n");
        exit(0);
    }
    else { // Parent: handle sending to client
        printf("Parent Process PID=%d PPID=%d (Sending to client)\n", getpid(), getppid());
        while(1){
            memset(buffer,0,MAX);
            fgets(buffer, MAX, stdin);
            if(strncmp(buffer,"exit",4)==0) break;
            write(clientfd, buffer, strlen(buffer));
        }
        close(clientfd);
    }
    return 0;
}

