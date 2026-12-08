#include<stdio.h>
#include<stdlib.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<unistd.h>
int main()
{
int serversocket,client_socket,bindstatus,a,b,sum=0;
struct sockaddr_in serveraddress;


serversocket=socket(AF_INET,SOCK_STREAM,0);
if(serversocket<0)
printf("socket failed");
serveraddress.sin_family=AF_INET;
serveraddress.sin_port=htons(9000);
//serveraddress.sin_addr.s_addr= htons("192.168.56.1");
serveraddress.sin_addr.s_addr= INADDR_ANY;

bindstatus=bind(serversocket,(struct sockaddr *)&serveraddress, sizeof(serveraddress));
if(bindstatus<0)
printf("binding failed\n");
else
printf("binding is successful\n");

listen(serversocket,3);
printf("Send reply to the client\n");

//clientsocket=accept(serversocket,( struct sockaddr *)&clientsocket, sizeof(clientsocket));
client_socket=accept(serversocket,NULL,NULL);
if(client_socket<0)
printf("connection is rejected by server\n");
else
printf("connection is accepted by server\n");
printf("\n");

//    STOP-AND-WAIT SIMPLEX - SENDER
//    Error control transmission

int TT;
int TP;
int maximum_packets;

int RTT;

int currentTime;
int packet;

int ackTime;
int acknowledgement;

int timeoutTime;

int packetNumber;


//    USER INPUT

printf("\nEnter Transmission Time (TT): ");
scanf("%d", &TT);

printf("Enter Propagation Time (TP): ");
scanf("%d", &TP);

//    INPUT VALIDATION

if (TT <= 0)
{
    printf("TT must be greater than 0.\n");
    return 0;
}

if (TP <= 0)
{
    printf("TP must be greater than 0.\n");
    return 0;
}

//    RTT CALCULATION

RTT = 2 * TP;
maximum_packets = 1 + (2 * TP) / TT;

printf("\n====================================\n");
printf("         STOP-AND-WAIT SIMPLEX\n");
printf("====================================\n");

printf("Transmission Time (TT) = %d\n", TT);
printf("Propagation Time (TP) = %d\n", TP);
printf("RTT = 2 x TP = %d\n", RTT);
printf("Timeout = 3 x RTT = %d\n", 3 * RTT);
printf("Total Packets = %d\n", maximum_packets);

send(client_socket,
    &maximum_packets,
    sizeof(maximum_packets),
     0);

currentTime = 0;

packetNumber = 0;

printf("\nTimer T0 = 0\n");


//    STOP-AND-WAIT SIMULATION

while (packetNumber < maximum_packets)
{
    
    currentTime = currentTime + 1;

    packet = packetNumber;

    printf("T%d = %d : Packet %d sent\n",
           currentTime,
           currentTime,
           packet);

    // EVERY SECOND PACKET IS LOST ON ITS FIRST TRANSMISSION

    if (packetNumber % 2 == 1)
    {
        timeoutTime = currentTime + (3 * RTT);

        while (currentTime < timeoutTime)
        {
            currentTime = currentTime + 1;

            printf("T%d = %d : Waiting for ACK %d\n",
                   currentTime,
                   currentTime,
                   packet);
        }

        printf("T%d = %d : Packet %d lost - Timeout after 3 RTT\n",
               currentTime,
               currentTime,
               packet);

        printf("T%d = %d : Packet %d retransmitted\n",
               currentTime,
               currentTime,
               packet);
    }

    if (send(client_socket,
             &packet,
             sizeof(packet),
             0) <= 0)
    {
        printf("Failed to send Packet %d.\n",
               packet);
        break;
    }

    ackTime = currentTime + RTT;

        // WAIT FOR ACK

    while (currentTime < ackTime)
    {
        currentTime = currentTime + 1;

        printf("T%d = %d : Waiting for ACK %d\n",
               currentTime,
               currentTime,
               packet);
    }

        // RECEIVE ACK

    if (recv(client_socket,
             &acknowledgement,
             sizeof(acknowledgement),
             0) <= 0)
    {
        printf("Failed to receive ACK %d.\n",
               packet);
        break;
    }

    if (acknowledgement == packet)
    {
        printf("T%d = %d : ACK %d received\n",
               currentTime,
               currentTime,
               acknowledgement);

        packetNumber = packetNumber + 1;
    }

}

printf("\n====================================\n");
printf("       TRANSMISSION COMPLETED\n");
printf("====================================\n");

printf("All %d packets transmitted successfully.\n",
    maximum_packets);

printf("Final ACK = ACK %d\n",
    maximum_packets - 1);

printf("Final ACK received at T%d\n",
       currentTime);

printf("Total Transmission Time = %d\n",
       currentTime);

close(serversocket);
return 0;

}



