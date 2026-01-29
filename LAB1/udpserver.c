#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <ctype.h>

#define MAX 1024
#define PORT 3388

// Function to check palindrome
int isPalindrome(char str[]) {
    int len = strlen(str);
    int i = 0, j = len - 1;
    while(i < j) {
        if(str[i] != str[j])
            return 0;
        i++; j--;
    }
    return 1;
}

// Count vowels
void countVowels(char str[], int *a, int *e, int *i_, int *o, int *u) {
    *a = *e = *i_ = *o = *u = 0;
    for(int k=0; str[k]!='\0'; k++){
        char ch = tolower(str[k]);
        if(ch=='a') (*a)++;
        else if(ch=='e') (*e)++;
        else if(ch=='i') (*i_)++;
        else if(ch=='o') (*o)++;
        else if(ch=='u') (*u)++;
    }
}

int main() {
    int sockfd;
    char buffer[MAX];
    struct sockaddr_in serveraddr, clientaddr;
    socklen_t len = sizeof(clientaddr);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);
    serveraddr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr*)&serveraddr, sizeof(serveraddr));

    printf("UDP Server running...\n");

    while(1) {
        memset(buffer, 0, MAX);
        recvfrom(sockfd, buffer, MAX, 0, (struct sockaddr*)&clientaddr, &len);

        // Check for termination
        if(strcmp(buffer, "Halt") == 0) {
            printf("Client requested halt. Server exiting...\n");
            break;
        }

        int length = strlen(buffer);
        int a,e,i_,o,u;
        countVowels(buffer,&a,&e,&i_,&o,&u);
        int palindrome = isPalindrome(buffer);

        char result[MAX];
        sprintf(result, "String: %s\nLength: %d\nPalindrome: %s\nVowels - a:%d e:%d i:%d o:%d u:%d",
                buffer, length, palindrome?"Yes":"No", a,e,i_,o,u);

        sendto(sockfd, result, strlen(result)+1, 0, (struct sockaddr*)&clientaddr, len);
    }

    close(sockfd);
    return 0;
}

