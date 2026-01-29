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
    int i = 0, j;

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
    for (j = 0; j < i; j++)
        fputc(arr[j], fp);
    fclose(fp);
}

int main()
{
    int sockfd, newsockfd, option;
    struct sockaddr_in serveraddr;
    char buffer[MAX], filename[100], str1[100], str2[100];
    FILE *fp;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(3388);
    serveraddr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr));
    listen(sockfd, 5);

    printf("TCP Server Waiting...\n");
    newsockfd = accept(sockfd, NULL, NULL);

    recv(newsockfd, filename, sizeof(filename), 0);

    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        send(newsockfd, "File not present", 20, 0);
        close(newsockfd);
        return 0;
    }
    else
    {
        send(newsockfd, "File present", 20, 0);
    }

    while (1)
    {
        recv(newsockfd, &option, sizeof(option), 0);

        if (option == 1)
        {
            int count = 0;
            char word[100], temp[100];

            recv(newsockfd, word, sizeof(word), 0);
            rewind(fp);

            while (fscanf(fp, "%s", temp) != EOF)
                if (strcmp(temp, word) == 0)
                    count++;

            if (count > 0)
                send(newsockfd, &count, sizeof(count), 0);
            else
                send(newsockfd, "String not found", 20, 0);
        }

        else if (option == 2)
        {
            recv(newsockfd, str1, sizeof(str1), 0);
            recv(newsockfd, str2, sizeof(str2), 0);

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
                send(newsockfd, "String replaced", 20, 0);
            else
                send(newsockfd, "String not found", 20, 0);
        }

        else if (option == 3)
        {
            reorder_file(filename);
            send(newsockfd, "File reordered", 20, 0);
        }

        else if (option == 4)
        {
            printf("Client disconnected\n");
            break;
        }
    }

    fclose(fp);
    close(newsockfd);
    close(sockfd);
    return 0;
}

