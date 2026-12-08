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
     
    char message[100];
    char pn[] = "11100010010";

    char temp[12];
    char encoded[1024] = "";
    
    printf("Enter the bit sequence: ");
    scanf("%99s", message);

    for(int i = 0; message[i] != '\0'; i++)
    {
        for(int j = 0; j < 11; j++)
        {
            if(message[i] == '0' && pn[j] == '0')
                temp[j] = '0';

            else if(message[i] == '0' && pn[j] == '1')
                temp[j] = '1';

            else if(message[i] == '1' && pn[j] == '0')
                temp[j] = '1';

            else if(message[i] == '1' && pn[j] == '1')
                temp[j] = '0';
        }

        temp[11] = '\0';
        strcat(encoded, temp);
    }

    printf("Original Message : %s\n", message);
    printf("Encoded Message  : %s\n", encoded);

    send(client_socket, encoded, strlen(encoded) + 1, 0);

    close(client_socket);
    close(serversocket);

    return 0;
}
