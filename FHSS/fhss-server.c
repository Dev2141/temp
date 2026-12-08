#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<unistd.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>

int main()
{
    int serversocket, client_socket, bindstatus;
    struct sockaddr_in serveraddress;

    char servermessage[256];
    int frequency[] = {1, 6, 11, 3, 9};

    serversocket = socket(AF_INET, SOCK_STREAM, 0);

    if(serversocket < 0)
        printf("Socket failed\n");

    serveraddress.sin_family = AF_INET;
    serveraddress.sin_port = htons(9000);
    serveraddress.sin_addr.s_addr = INADDR_ANY;

    bindstatus = bind(serversocket, (struct sockaddr *)&serveraddress, sizeof(serveraddress));

    if(bindstatus < 0)
        printf("Binding failed\n");
    else
        printf("Binding successful\n");

    listen(serversocket, 3);

    printf("Waiting for client...\n");

    client_socket = accept(serversocket, NULL, NULL);

    if(client_socket < 0)
        printf("Connection rejected\n");
    else
        printf("Client Connected\n\n");

    for(int i = 0; i < 5; i++)
    {
        sprintf(servermessage,
                "Frequency Hop -> Channel %d",
                frequency[i]);

        send(client_socket,
             servermessage,
             strlen(servermessage)+1,
             0);

        printf("Sending : %s\n", servermessage);

        sleep(1);
    }

    close(client_socket);
    close(serversocket);

    return 0;
}
