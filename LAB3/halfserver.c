#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 3388
#define MAX 1024

// Swap helper
void swap(char *x, char *y){
    char temp = *x;
    *x = *y;
    *y = temp;
}

// Recursive permutation function
void permute(char *str, int l, int r, char *result){
    if(l == r){
        strcat(result, str);
        strcat(result, "\n");
    } else {
        for(int i = l; i <= r; i++){
            swap((str + l), (str + i));
            permute(str, l+1, r, result);
            swap((str + l), (str + i)); // backtrack
        }
    }
}

int main() {
    int sockfd;
    struct sockaddr_in serveraddr, clientaddr;
    char buffer[MAX];
    socklen_t len = sizeof(clientaddr);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if(sockfd < 0){ perror("Socket creation failed"); exit(1); }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);
    serveraddr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr*)&serveraddr, sizeof(serveraddr));
    printf("UDP Server running...\n");

    while(1){
        memset(buffer,0,MAX);
        recvfrom(sockfd, buffer, MAX, 0, (struct sockaddr*)&clientaddr, &len);

        if(strcmp(buffer,"Halt")==0){
            printf("Client requested halt. Server exiting...\n");
            break;
        }

        printf("Received string: %s\n", buffer);

        char result[MAX] = "";
        permute(buffer, 0, strlen(buffer)-1, result);

        sendto(sockfd, result, strlen(result)+1, 0, (struct sockaddr*)&clientaddr, len);
    }

    close(sockfd);
    return 0;
}

