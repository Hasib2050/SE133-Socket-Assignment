
#include <stdio.h>
#include <string.h>
#include <winsock2.h>

int main()
{
    WSADATA wsa;
    SOCKET client;
    struct sockaddr_in address;
    char message[256];
    int n;


    
    WSAStartup(MAKEWORD(2, 2), &wsa);

    
    client = socket(AF_INET, SOCK_STREAM, 0);

    
    address.sin_family = AF_INET;
    address.sin_port = htons(5000);
    address.sin_addr.s_addr = inet_addr("127.0.0.1");

   
    connect(client, (struct sockaddr *)&address, sizeof(address));

    printf("Connected to server!\n");

    while(1)
    {
        
        printf("Client: ");
        fgets(message, 256, stdin);

        send(client, message, strlen(message), 0);

        if(strncmp(message, "Bye", 3) == 0)
            break;

        
        memset(message, 0, sizeof(message));
        n = recv(client, message, 255, 0);

        if(n <= 0)
            break;

        message[n] = '\0';
        printf("Server: %s", message);

        if(strncmp(message, "Bye", 3) == 0)
            break;
    }

    
    closesocket(client);

   
    WSACleanup();

    return 0;
}
