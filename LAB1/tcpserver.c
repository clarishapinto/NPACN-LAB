#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define MAX 1024

// Function to sort ascending
void sort_asc(int arr[], int n) {
    int temp;
    for(int i=0;i<n-1;i++)
        for(int j=i+1;j<n;j++)
            if(arr[i] > arr[j]){
                temp = arr[i]; arr[i] = arr[j]; arr[j] = temp;
            }
}

// Function to sort descending
void sort_desc(int arr[], int n) {
    int temp;
    for(int i=0;i<n-1;i++)
        for(int j=i+1;j<n;j++)
            if(arr[i] < arr[j]){
                temp = arr[i]; arr[i] = arr[j]; arr[j] = temp;
            }
}

// Split odd and even
void split_odd_even(int arr[], int n, char *result) {
    char temp[1024] = "";
    strcat(result, "Odd: ");
    for(int i=0;i<n;i++)
        if(arr[i]%2!=0){
            char buf[10]; sprintf(buf,"%d ",arr[i]);
            strcat(result,buf);
        }
    strcat(result,"\nEven: ");
    for(int i=0;i<n;i++)
        if(arr[i]%2==0){
            char buf[10]; sprintf(buf,"%d ",arr[i]);
            strcat(result,buf);
        }
}

int main(){
    int sockfd, clientfd;
    struct sockaddr_in serveraddr, clientaddr;
    socklen_t len;
    int n;
    char buffer[MAX];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(3388);
    serveraddr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd,(struct sockaddr*)&serveraddr,sizeof(serveraddr));
    listen(sockfd,5);

    printf("Server waiting...\n");
    len = sizeof(clientaddr);
    clientfd = accept(sockfd,(struct sockaddr*)&clientaddr,&len);

    while(1){
        // Receive choice
        int choice;
        recv(clientfd,&choice,sizeof(choice),0);
        if(choice==4){ // Exit
            printf("Client exited\n");
            break;
        }

        // Receive array size
        recv(clientfd,&n,sizeof(n),0);
        int arr[n];
        recv(clientfd,arr,sizeof(arr),0);

        char result[MAX];
        memset(result,0,sizeof(result));

        switch(choice){
            case 1: // Search
            {
                int num, found=0;
                recv(clientfd,&num,sizeof(num),0);
                for(int i=0;i<n;i++)
                    if(arr[i]==num) found++;
                if(found)
                    sprintf(result,"Number %d found %d times",num,found);
                else
                    sprintf(result,"Number not found");
                break;
            }
            case 2: // Sort ascending
                sort_asc(arr,n);
                sprintf(result,"Sorted Ascending: ");
                for(int i=0;i<n;i++){
                    char buf[10]; sprintf(buf,"%d ",arr[i]);
                    strcat(result,buf);
                }
                break;
            case 3: // Split odd/even
                split_odd_even(arr,n,result);
                break;
        }

        // Send result back to client
        send(clientfd,result,sizeof(result),0);
    }

    close(clientfd);
    close(sockfd);
    return 0;
}

