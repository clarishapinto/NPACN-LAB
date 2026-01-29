#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 3388
#define MAX 1024

int main() {
    int sockfd;
    struct sockaddr_in serveraddr;
    char buffer[MAX];
    socklen_t len = sizeof(serveraddr);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if(sockfd < 0){ perror("Socket creation failed"); exit(1); }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    printf("UDP Client ready.\n");

    while(1){
        printf("\nEnter string (Halt to exit): ");
        scanf(" %[^\n]", buffer);

        sendto(sockfd, buffer, strlen(buffer)+1, 0, (struct sockaddr*)&serveraddr, len);

        if(strcmp(buffer,"Halt")==0){
            printf("Exiting client...\n");
            break;
        }

        char result[MAX];
        memset(result,0,MAX);
        recvfrom(sockfd, result, MAX, 0, (struct sockaddr*)&serveraddr, &len);

        printf("\nAll permutations:\n%s\n", result);
    }

    close(sockfd);
    return 0;
}

