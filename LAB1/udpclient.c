#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <ctype.h>

#define MAX 1024
#define PORT 3388

int main() {
    int sockfd;
    char buffer[MAX];
    struct sockaddr_in serveraddr;
    socklen_t len = sizeof(serveraddr);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    while(1) {
        printf("\nEnter a string (Halt to exit): ");
        scanf(" %[^\n]", buffer); // read entire line with spaces

        sendto(sockfd, buffer, strlen(buffer)+1, 0, (struct sockaddr*)&serveraddr, len);

        if(strcmp(buffer,"Halt")==0){
            printf("Exiting client...\n");
            break;
        }

        char result[MAX];
        recvfrom(sockfd, result, MAX, 0, (struct sockaddr*)&serveraddr, &len);
        printf("\nServer Response:\n%s\n", result);
    }

    close(sockfd);
    return 0;
}

