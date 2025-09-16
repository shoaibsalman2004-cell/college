#include <winsock2.h>      // Windows socket library
#include <ws2tcpip.h>      // Additional networking functions
#include <stdio.h>         // Standard I/O functions
#include <stdlib.h>        // Standard library functions
#include <string.h>        // String manipulation functions

#pragma comment(lib, "ws2_32.lib")  // Link with Winsock library

int main() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {  // Initialize Winsock
        printf("WSAStartup failed.\n");
        return 1;
    }

    int CreateSocket = 0, n = 0;
    char dataReceived[1024];
    struct sockaddr_in ipOfServer;

    memset(dataReceived, '0', sizeof(dataReceived));

    // Create socket
    CreateSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (CreateSocket == INVALID_SOCKET) {
        printf("Socket not created.\n");
        WSACleanup();
        return 1;
    }

    ipOfServer.sin_family = AF_INET;
    ipOfServer.sin_port = htons(2017);  // Server port
    ipOfServer.sin_addr.s_addr = inet_addr("127.0.0.1");  // Localhost IP address

    // Connect to the server
    if (connect(CreateSocket, (struct sockaddr *)&ipOfServer, sizeof(ipOfServer)) < 0) {
        printf("Connection failed due to port and IP problems.\n");
        closesocket(CreateSocket);
        WSACleanup();
        return 1;
    }

    // Read data from the server
    while ((n = recv(CreateSocket, dataReceived, sizeof(dataReceived) - 1, 0)) > 0) {
        dataReceived[n] = 0;
        if (fputs(dataReceived, stdout) == EOF) {
            printf("\nStandard output error.");
        }
        printf("\n");
    }

    if (n < 0) {
        printf("Error in receiving data.\n");
    }

    // Clean up and close the socket
    closesocket(CreateSocket);
    WSACleanup();
    return 0;
}

