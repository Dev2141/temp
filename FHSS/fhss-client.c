#include<stdio.h>
#include<stdlib.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<unistd.h>

int main()
{
    int clientsocket;
    struct sockaddr_in serveraddress;

    clientsocket = socket(AF_INET, SOCK_STREAM, 0);

    if(clientsocket < 0)
        printf("Socket not created\n");
    else
        printf("Socket created successfully\n");

    serveraddress.sin_family = AF_INET;
    serveraddress.sin_port = htons(9000);
    serveraddress.sin_addr.s_addr = INADDR_ANY;

    if(connect(clientsocket,
              (struct sockaddr *)&serveraddress,
              sizeof(serveraddress)) == -1)
    {
        printf("Connection failed\n");
        return 0;
    }

    printf("Connection established\n\n");

    char serverresponse[256];

    while(recv(clientsocket,
               serverresponse,
               sizeof(serverresponse),
               0) > 0)
    {
        printf("Received : %s\n", serverresponse);
    }

    close(clientsocket);

    return 0;
}
