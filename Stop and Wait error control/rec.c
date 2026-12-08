#include<stdio.h>
#include<stdlib.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<unistd.h>
int main()
{
//create Socket
int clientsocket,a,b,sum;
//char serverresponse[256];
struct sockaddr_in serveraddress;

clientsocket=socket(AF_INET,SOCK_STREAM,0);// create socket
//SOCKET function returns the integer
if(clientsocket<0)
printf("socket is not created\n");
else 
printf("socket is created succesfully\n");

serveraddress.sin_family=AF_INET;
serveraddress.sin_port=htons(9000);
//serveraddress.sin_addr.s_addr= htons("192.168.56.1");
serveraddress.sin_addr.s_addr= INADDR_ANY;

int constatus=connect(clientsocket,(struct sockaddr *) &serveraddress, sizeof(serveraddress));
 
 if(constatus==-1)
 printf("there was an error in the connection\n");
 else 
 printf("connection is estableshed");
 

//    STOP-AND-WAIT SIMPLEX - RECEIVER
//    Error control transmission

int maximum_packets;
int packet;
int acknowledgement;

int receivedPackets;


//    RECEIVE TOTAL NUMBER OF PACKETS

if (recv(clientsocket,
         &maximum_packets,
         sizeof(maximum_packets),
         0) <= 0)
{
    printf("Failed to receive total number of packets.\n");
    return 0;
}


printf("\n====================================\n");
printf("         STOP-AND-WAIT SIMPLEX\n");
printf("             RECEIVER\n");
printf("====================================\n");

printf("Total Packets = %d\n",
    maximum_packets);




receivedPackets = 0;



while (receivedPackets < maximum_packets)
{

    if (recv(clientsocket,
             &packet,
             sizeof(packet),
             0) <= 0)
    {
        printf("Connection closed by sender.\n");
        break;
    }


    printf("Receiver: Packet %d received\n",
           packet);

    if (packet % 2 == 1)
    {
        printf("Receiver: Packet %d received after retransmission\n",
               packet);
    }

        // SEND ACK

    acknowledgement = packet;

    if (send(clientsocket,
             &acknowledgement,
             sizeof(acknowledgement),
             0) <= 0)
    {
        printf("Failed to send ACK %d.\n",
               acknowledgement);

        break;
    }


    printf("Receiver: ACK %d sent\n",
           acknowledgement);

    receivedPackets = receivedPackets + 1;
}


printf("\n====================================\n");
printf("        RECEIVER COMPLETED\n");
printf("====================================\n");

printf("Packets Received = %d\n",
       receivedPackets);

printf("All packets received successfully.\n");

 close(clientsocket);
 
 return 0;
 
 }
 

