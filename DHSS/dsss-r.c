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

    char serverresponse[1024];
    char pn[] = "11100010010";
    char temp[12];

    recv(clientsocket, serverresponse, sizeof(serverresponse), 0);

    printf("Received Encoded Message : %s\n", serverresponse);

    printf("Decoded Message : ");

    for(int i = 0; serverresponse[i] != '\0'; i += 11)
    {
        int one = 0;

        for(int j = 0; j < 11; j++)
        {
            if(serverresponse[i+j] == '0' && pn[j] == '0')
                temp[j] = '0';

            else if(serverresponse[i+j] == '0' && pn[j] == '1')
                temp[j] = '1';

            else if(serverresponse[i+j] == '1' && pn[j] == '0')
                temp[j] = '1';

            else if(serverresponse[i+j] == '1' && pn[j] == '1')
                temp[j] = '0';
        }

        temp[11] = '\0';

        one = 1;
        for(int j = 0; j < 11; j++)
        {
            if(temp[j] != '1')
            {
                one = 0;
                break;
            }
        }

        if(one)
            printf("1");
        else
            printf("0");
    }

    printf("\n");

    close(clientsocket);

    return 0;
}
