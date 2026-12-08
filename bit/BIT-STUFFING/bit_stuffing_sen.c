#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<unistd.h>

int main() {
    int serversocket, client_socket, bindstatus;
    struct sockaddr_in serveraddress;

    serversocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serversocket < 0)
        printf("socket failed");

    serveraddress.sin_family = AF_INET;
    serveraddress.sin_port = htons(9000);
    serveraddress.sin_addr.s_addr = INADDR_ANY;

    bindstatus = bind(serversocket, (struct sockaddr *)&serveraddress, sizeof(serveraddress));
    if (bindstatus < 0)
        printf("binding failed\n");
    else
        printf("binding is successful\n");

    listen(serversocket, 3);
    printf("Send reply to the client\n");

    client_socket = accept(serversocket, NULL, NULL);
    if (client_socket < 0)
        printf("connection is rejected by server\n");
    else
        printf("connection is accepted by server\n");
    printf("\n");

    // ---- Bit Stuffing Logic ----
    char stuffed_bytes[1000];
    char flag[9] = "01111110";
    char bit_stuffed_data[2000];
    char final_frame[3000];
    int i, ones_count = 0, t = 0, f = 0;

    printf("Enter byte-stuffed data: ");
    scanf("%s", stuffed_bytes);

    // Bit stuffing: insert 0 after every 5 consecutive 1s
    for (i = 0; stuffed_bytes[i] != '\0'; i++) {
        bit_stuffed_data[t++] = stuffed_bytes[i];

        if (stuffed_bytes[i] == '1') {
            ones_count++;

            if (ones_count == 5) {
                bit_stuffed_data[t++] = '0';
                ones_count = 0;
            }
        } else {
            ones_count = 0;
        }
    }

    bit_stuffed_data[t] = '\0';

    // Add boundary flags
    for (i = 0; flag[i] != '\0'; i++) {
        final_frame[f++] = flag[i];
    }

    for (i = 0; bit_stuffed_data[i] != '\0'; i++) {
        final_frame[f++] = bit_stuffed_data[i];
    }

    for (i = 0; flag[i] != '\0'; i++) {
        final_frame[f++] = flag[i];
    }

    final_frame[f] = '\0';

    printf("Final frame: %s\n", final_frame);

    // Send the final frame to the client
    send(client_socket, final_frame, sizeof(final_frame), 0);

    close(serversocket);
    return 0;
}

