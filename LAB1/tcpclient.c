#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX 1024

int main(){
    int sockfd;
    struct sockaddr_in serveraddr;
    sockfd = socket(AF_INET, SOCK_STREAM,0);

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(3388);
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sockfd,(struct sockaddr*)&serveraddr,sizeof(serveraddr));

    while(1){
        int n, choice;
        printf("\nEnter number of elements: ");
        scanf("%d",&n);
        int arr[n];
        printf("Enter elements: ");
        for(int i=0;i<n;i++)
            scanf("%d",&arr[i]);

        printf("\nMenu:\n1. Search\n2. Sort ascending\n3. Split odd/even\n4. Exit\nEnter choice: ");
        scanf("%d",&choice);

        send(sockfd,&choice,sizeof(choice),0);
        if(choice==4) break;

        send(sockfd,&n,sizeof(n),0);
        send(sockfd,arr,sizeof(arr),0);

        if(choice==1){
            int num;
            printf("Enter number to search: ");
            scanf("%d",&num);
            send(sockfd,&num,sizeof(num),0);
        }

        char result[MAX];
        recv(sockfd,result,sizeof(result),0);
        printf("\nResult:\n%s\n",result);
    }

    close(sockfd);
    return 0;
}

