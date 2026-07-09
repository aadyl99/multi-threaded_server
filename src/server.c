#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include "../include/server.h"

#pragma comment(lib, "ws2_32.lib")

#define BUFFER_SIZE 30000

void start_server(int port){
    WSADATA wsa;
    SOCKET server_socket, client_socket;

    struct sockaddr_in server_addr,client_addr;

    int client_len = sizeof(client_addr);

    char buffer[BUFFER_SIZE];

// WINSHOCK INITIALIZATION

    if (WSAStartup(MAKEWORD(2,2),&wsa) != 0){

        printf("WSAStartup Failed\n");
        return;
    }
    printf("[+] Winshock Initialized\n");

//CREATING SOCKETS
   server_socket = socket(AF_INET, SOCK_STREAM, 0);

   if(server_socket == INVALID_SOCKET){
    printf("Socket ceration failed\n");

    WSACleanup();
    return ;
   }

   printf("[+] Socket Created\n");

//CONFIGURE SERVER
   server_addr.sin_family = AF_INET;
   server_addr.sin_addr.s_addr = INADDR_ANY;
   server_addr.sin_port = htons(port);


// BIND SOCKET
   if(bind(server_socket,(struct sockaddr*)&server_addr,sizeof(server_addr)) < 0){
    printf("BindING Failed\n");
    closesocket(server_socket);
    WSACleanup();
    return ;
   }
   printf("[+] Bind Successful\n");

// LISTEN 
   listen(server_socket, 10);

   printf("[+] Server listening on port %d\n", port);

   while(1){
    //ACCEPT CLIENT 

    client_socket = accept(server_socket,(struct sockaddr*)&client_addr,&client_len);

    if (client_socket == INVALID_SOCKET){
        printf("Client accept failed\n");

        continue;
    }

    printf("[+] Client Connected\n");

    //CLLEAAR BUFFER
    memset(buffer,0,BUFFER_SIZE);

    //RECIEVE REQUEST
    recv(client_socket, buffer, BUFFER_SIZE, 0);
    

    printf(" =======REQUEST===== \n");

    printf("%s\n", buffer);

    // HTTP RESPONSE
    char method[10];
    char route[100];

    sscanf(buffer, "%s %s", method, route);

    printf("Method: %s\n", method);
    printf("Route: %s\n", route);

    char filepath[256];

    if (strcmp(route, "/")==0){
        strcpy(filepath, "public/index.html");
    }
    else {
        sprintf(filepath, "public%s.html", route);
    }

    FILE *file = fopen(filepath,"r");


    if (file == NULL) {
    char *not_found =
        "HTTP/1.1 404 Not Found\r\n"
        "Content-Type: text/html\r\n\r\n"
        "<h1>404 Not Found</h1>";

    send(client_socket,
         not_found,
         strlen(not_found),
         0);
    }
    else {

    char file_data[10000] = {0};

    fread(file_data,
          1,
          sizeof(file_data),
          file);

    char header[] =
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n\r\n";

    send(client_socket,
         header,
         strlen(header),
         0);
     send(client_socket,
         file_data,
         strlen(file_data),
         0);

    fclose(file);
    }

    closesocket(client_socket);
   }
   closesocket(server_socket);

   WSACleanup();
}
