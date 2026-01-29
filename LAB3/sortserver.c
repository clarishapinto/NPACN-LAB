#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 4000
#define MAX 1024

// Helper function to sort characters descending
void sort_desc(char *arr, int n){
    for(int i=0; i<n-1; i++){
        for(int j=i+1; j<n; j++){
            if(arr[i] < arr[j]){
                char temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

// Helper function to sort numbers ascending
void sort_asc(int *arr, int n){
    for(int i=0; i<n-1; i++){
        for(int j=i+1; j<n; j++){
            if(arr[i] > arr[j]){
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }
}

int main() {
    int sockfd, clientfd;
    struct sockaddr_in serveraddr, clientaddr;
    socklen_t len = sizeof(clientaddr);
    char buffer[MAX];

    // Create TCP socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd < 0){ perror("Socket creation failed"); exit(1); }

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(PORT);
    serveraddr.sin_addr.s_addr = INADDR_ANY;

    if(bind(sockfd, (struct sockaddr*)&serveraddr, sizeof(serveraddr)) < 0){
        perror("Bind failed"); exit(1);
    }

    listen(sockfd, 5);
    printf("Server listening on port %d...\n", PORT);

    clientfd = accept(sockfd, (struct sockaddr*)&clientaddr, &len);
    if(clientfd < 0){ perror("Accept failed"); exit(1); }
    printf("Client connected.\n");

    // Receive alphanumeric string from client
    memset(buffer,0,MAX);
    read(clientfd, buffer, MAX);
    printf("Received string: %s\n", buffer);

    pid_t pid = fork();
    if(pid < 0){ perror("Fork failed"); exit(1); }

    if(pid == 0){ // Child process -> numbers ascending
        char numbers[MAX] = "";
        int num_count = 0, nums[MAX];

        for(int i=0; i<strlen(buffer); i++){
            if(buffer[i] >= '0' && buffer[i] <= '9'){
                nums[num_count++] = buffer[i]-'0';
            }
        }

        sort_asc(nums, num_count);

        char result[MAX] = "";
        for(int i=0; i<num_count; i++){
            char temp[2];
            sprintf(temp,"%d", nums[i]);
            strcat(result, temp);
        }

        char message[MAX];
        sprintf(message,"Child PID=%d, Numbers Ascending: %s", getpid(), result);
        write(clientfd, message, strlen(message)+1);
        exit(0);
    } else { // Parent process -> characters descending
        char chars[MAX] = "";
        int char_count = 0;

        for(int i=0; i<strlen(buffer); i++){
            if((buffer[i] >= 'A' && buffer[i] <= 'Z') || (buffer[i] >= 'a' && buffer[i] <= 'z')){
                chars[char_count++] = buffer[i];
            }
        }

        sort_desc(chars, char_count);
        chars[char_count] = '\0';

        char message[MAX];
        sprintf(message,"Parent PID=%d, Characters Descending: %s", getpid(), chars);
        write(clientfd, message, strlen(message)+1);
    }

    close(clientfd);
    close(sockfd);
    return 0;
}

