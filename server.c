
#include <stdio.h>
#include <string.h>
#include <winsock2.h>

int main()
{
    WSADATA wsa;
    SOCKET server, client;
    struct sockaddr_in address;
    char message[256];
    int n;

   
    WSAStartup(MAKEWORD(2, 2), &wsa);

    
    server = socket(AF_INET, SOCK_STREAM, 0);

    
    address.sin_family = AF_INET;
    address.sin_port = htons(5000);
    address.sin_addr.s_addr = INADDR_ANY;

    
    bind(server, (struct sockaddr *)&address, sizeof(address));

    
    listen(server, 5);

    printf("Server is waiting for client...\n");

    
    client = accept(server, NULL, NULL);

    printf("Client connected!\n");

    while(1)
    {
       
        memset(message, 0, sizeof(message));
        n = recv(client, message, 255, 0);

        if(n <= 0)
            break;

        message[n] = '\0';
        printf("Client: %s", message);

        if(strncmp(message, "Bye", 3) == 0)
            break;

       
        printf("Server: ");
        fgets(message, 256, stdin);

        send(client, message, (int)strlen(message), 0);

        if(strncmp(message, "Bye", 3) == 0)
            break;
    }

    
    closesocket(client);
    closesocket(server);

    
    WSACleanup();

    return 0;
}
