#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<sys/types.h>
#include<sys/socket.h>
#include<netinet/in.h>
#include<unistd.h>

int main() {
    int clientsocket;
    struct sockaddr_in serveraddress;

    clientsocket = socket(AF_INET, SOCK_STREAM, 0);
    if (clientsocket < 0)
        printf("socket is not created\n");
    else
        printf("socket is created succesfully\n");

    serveraddress.sin_family = AF_INET;
    serveraddress.sin_port = htons(9000);
    serveraddress.sin_addr.s_addr = INADDR_ANY;

    int constatus = connect(clientsocket, (struct sockaddr *)&serveraddress, sizeof(serveraddress));

    if (constatus == -1)
        printf("there was an error in the connection\n");
    else
        printf("connection is estableshed\n");

    char serverresponse[3000];
    int len2 = sizeof(serverresponse) - 1;
    int bytes_received = recv(clientsocket, serverresponse, len2, 0);

    if (bytes_received <= 0) {
        printf("No response received from the server\n");
        close(clientsocket);
        return 1;
    }

    serverresponse[bytes_received] = '\0';
    printf("The reply from the server is:%s\n", serverresponse);

    // ---- Bit Destuffing Logic ----
    char FLAG[9] = "01111110";
    char remaining_data[2000];
    char bit_destuffed_data[2000];
    int i, j, k, len, startFlag, endFlag;
    int ones_count = 0;

    // Find frame length
    len = 0;
    while (serverresponse[len] != '\0') {
        len++;
    }

    // Check start and end flag
    startFlag = 1;
    endFlag = 1;

    if (len < 16) {
        printf("Invalid Frame\n");
        close(clientsocket);
        return 0;
    }

    for (i = 0; i < 8; i++) {
        if (serverresponse[i] != FLAG[i]) {
            startFlag = 0;
            break;
        }
    }

    for (i = 0; i < 8; i++) {
        if (serverresponse[len - 8 + i] != FLAG[i]) {
            endFlag = 0;
            break;
        }
    }

    if (!startFlag || !endFlag) {
        printf("Invalid Frame\n");
        close(clientsocket);
        return 0;
    }

    // Remove boundary flags
    k = 0;
    for (i = 8; i < len - 8; i++) {
        remaining_data[k++] = serverresponse[i];
    }
    remaining_data[k] = '\0';

    // Bit destuffing: remove 0 after every 5 consecutive 1s in the bit stream
    j = 0;
    ones_count = 0;
    i = 0;

    while (i < k) {
        if (remaining_data[i] == '1') {
            bit_destuffed_data[j++] = '1';
            ones_count++;

            if (ones_count == 5) {
                if (i + 1 < k && remaining_data[i + 1] == '0') {
                    i++; // skip inserted 0
                } else {
                    printf("Invalid Bit Stuffing\n");
                    close(clientsocket);
                    return 0;
                }
                ones_count = 0;
            }
        } else {
            bit_destuffed_data[j++] = '0';
            ones_count = 0;
        }

        i++;
    }

    bit_destuffed_data[j] = '\0';

    printf("Bit-destuffed data: %s\n", bit_destuffed_data);

    close(clientsocket);
    return 0;
}

