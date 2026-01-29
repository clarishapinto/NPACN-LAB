#include <stdio.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <arpa/inet.h>

#define MAX 1024

int main()
{
    int sockfd, option, count;
    struct sockaddr_in serveraddr;
    socklen_t len;
    char filename[100], buffer[MAX], str1[100], str2[100];

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(3388);
    serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    len = sizeof(serveraddr);

    printf("Enter file name: ");
    scanf("%s", filename);

    sendto(sockfd, filename, sizeof(filename), 0,
           (struct sockaddr *)&serveraddr, len);

    recvfrom(sockfd, buffer, sizeof(buffer), 0,
             (struct sockaddr *)&serveraddr, &len);

    if (strcmp(buffer, "File not present") == 0)
    {
        printf("File not present\n");
        close(sockfd);
        return 0;
    }

    while (1)
    {
        printf("\n1.Search\n2.Replace\n3.Reorder\n4.Exit\n");
        printf("Enter option: ");
        scanf("%d", &option);

        sendto(sockfd, &option, sizeof(option), 0,
               (struct sockaddr *)&serveraddr, len);

        if (option == 1)
        {
            printf("Enter string to search: ");
            scanf("%s", str1);

            sendto(sockfd, str1, sizeof(str1), 0,
                   (struct sockaddr *)&serveraddr, len);

            recvfrom(sockfd, &count, sizeof(count), 0,
                     (struct sockaddr *)&serveraddr, &len);

            printf("Occurrences: %d\n", count);
        }

        else if (option == 2)
        {
            printf("Enter string to replace: ");
            scanf("%s", str1);
            printf("Enter new string: ");
            scanf("%s", str2);

            sendto(sockfd, str1, sizeof(str1), 0,
                   (struct sockaddr *)&serveraddr, len);
            sendto(sockfd, str2, sizeof(str2), 0,
                   (struct sockaddr *)&serveraddr, len);

            recvfrom(sockfd, buffer, sizeof(buffer), 0,
                     (struct sockaddr *)&serveraddr, &len);

            printf("%s\n", buffer);
        }

        else if (option == 3)
        {
            recvfrom(sockfd, buffer, sizeof(buffer), 0,
                     (struct sockaddr *)&serveraddr, &len);
            printf("%s\n", buffer);
        }

        else if (option == 4)
        {
            close(sockfd);
            break;
        }
    }

    return 0;
}

