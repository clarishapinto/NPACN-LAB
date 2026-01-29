#include <stdio.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <stdlib.h>

#define MAX 1024

void reorder_file(char *filename)
{
    FILE *fp;
    char ch, arr[MAX];
    int i = 0;

    fp = fopen(filename, "r");
    while ((ch = fgetc(fp)) != EOF)
        arr[i++] = ch;
    fclose(fp);

    for (int x = 0; x < i - 1; x++)
        for (int y = x + 1; y < i; y++)
            if (arr[x] > arr[y])
            {
                char temp = arr[x];
                arr[x] = arr[y];
                arr[y] = temp;
            }

    fp = fopen(filename, "w");
    for (int j = 0; j < i; j++)
        fputc(arr[j], fp);
    fclose(fp);
}

int main()
{
    int sockfd, option;
    struct sockaddr_in serveraddr, clientaddr;
    socklen_t len;
    char filename[100], buffer[MAX], str1[100], str2[100];
    FILE *fp;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(3388);
    serveraddr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr));

    len = sizeof(clientaddr);
    recvfrom(sockfd, filename, sizeof(filename), 0,
             (struct sockaddr *)&clientaddr, &len);

    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        strcpy(buffer, "File not present");
        sendto(sockfd, buffer, sizeof(buffer), 0,
               (struct sockaddr *)&clientaddr, len);
        close(sockfd);
        return 0;
    }
    else
    {
        strcpy(buffer, "File present");
        sendto(sockfd, buffer, sizeof(buffer), 0,
               (struct sockaddr *)&clientaddr, len);
    }

    while (1)
    {
        recvfrom(sockfd, &option, sizeof(option), 0,
                 (struct sockaddr *)&clientaddr, &len);

        if (option == 1)
        {
            int count = 0;
            char word[100], temp[100];

            recvfrom(sockfd, word, sizeof(word), 0,
                     (struct sockaddr *)&clientaddr, &len);

            rewind(fp);
            while (fscanf(fp, "%s", temp) != EOF)
                if (strcmp(temp, word) == 0)
                    count++;

            sendto(sockfd, &count, sizeof(count), 0,
                   (struct sockaddr *)&clientaddr, len);
        }

        else if (option == 2)
        {
            recvfrom(sockfd, str1, sizeof(str1), 0,
                     (struct sockaddr *)&clientaddr, &len);
            recvfrom(sockfd, str2, sizeof(str2), 0,
                     (struct sockaddr *)&clientaddr, &len);

            FILE *fp1 = fopen(filename, "r");
            FILE *fp2 = fopen("temp.txt", "w");
            int found = 0;
            char word[100];

            while (fscanf(fp1, "%s", word) != EOF)
            {
                if (strcmp(word, str1) == 0)
                {
                    fprintf(fp2, "%s ", str2);
                    found = 1;
                }
                else
                    fprintf(fp2, "%s ", word);
            }

            fclose(fp1);
            fclose(fp2);
            remove(filename);
            rename("temp.txt", filename);

            if (found)
                strcpy(buffer, "String replaced");
            else
                strcpy(buffer, "String not found");

            sendto(sockfd, buffer, sizeof(buffer), 0,
                   (struct sockaddr *)&clientaddr, len);
        }

        else if (option == 3)
        {
            reorder_file(filename);
            strcpy(buffer, "File reordered");
            sendto(sockfd, buffer, sizeof(buffer), 0,
                   (struct sockaddr *)&clientaddr, len);
        }

        else if (option == 4)
        {
            break;
        }
    }

    fclose(fp);
    close(sockfd);
    return 0;
}

