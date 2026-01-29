#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 4000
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

    printf("Enter an alphanumeric string: ");
    scanf("%s", buffer);

    write(sockfd, buffer, strlen(buffer)+1);

    // Receive parent and child results
    memset(buffer,0,MAX);
    read(sockfd, buffer, MAX);
    printf("%s\n", buffer);

    memset(buffer,0,MAX);
    read(sockfd, buffer, MAX);
    printf("%s\n", buffer);

    close(sockfd);
    return 0;
}

