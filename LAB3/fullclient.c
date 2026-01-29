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
    int sockfd;
    struct sockaddr_in serveraddr;
    char buffer[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd < 0){ perror("Socket creation failed"); exit(1); }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(connect(sockfd, (struct sockaddr*)&serveraddr, sizeof(serveraddr)) < 0){
        perror("Connection failed"); exit(1);
    }

    printf("Connected to server.\n");

    // Fork for full duplex
    pid_t pid = fork();
    if(pid < 0){ perror("Fork failed"); exit(1); }

    if(pid == 0) { // Child: handle reading from server
        printf("Child Process PID=%d PPID=%d (Reading from server)\n", getpid(), getppid());
        while(1){
            memset(buffer,0,MAX);
            int n = read(sockfd, buffer, MAX);
            if(n <= 0) break;
            printf("Server: %s\n", buffer);
        }
        exit(0);
    }
    else { // Parent: handle sending to server
        printf("Parent Process PID=%d PPID=%d (Sending to server)\n", getpid(), getppid());
        while(1){
            memset(buffer,0,MAX);
            fgets(buffer, MAX, stdin);
            if(strncmp(buffer,"exit",4)==0) break;
            write(sockfd, buffer, strlen(buffer));
        }
        close(sockfd);
    }

    return 0;
}

