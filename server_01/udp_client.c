#include <sys/socket.h>
#include <stdio.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>


char serverName[64];
int serverPort = 0;

int main(){
    strcpy(serverName, "hostname");
    serverPort = 12000;
    
    int client_socket = socket(AF_INET, SOCK_DGRAM, 0);
    if(client_socket < 0){
        perror("socket creation failed\n");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in client_addr;
    memset(&client_addr, 0, sizeof(client_addr));

    client_addr.sin_family = AF_INET;
    client_addr.sin_port = htons(12000);


    if(inet_pton(AF_INET, "127.0.0.1", &client_addr.sin_addr) <= 0){
        perror("invalid ip address\n");
        close(client_socket);
        exit(EXIT_FAILURE);
    }

    int isDone = 0;
    while(!isDone){
        char message[1024];
        scanf(" %[^\n]", message);
        if(strcmp(message, "exit") == 0){
                printf("Exit code received. Exitting client...\n");
                isDone = 1;
                continue;
        }

        socklen_t addr_len = sizeof(client_addr);
        sendto(client_socket, message, strlen(message), 0, (struct sockaddr*)&client_addr, sizeof(client_addr));
        ssize_t bytes_received = recvfrom(client_socket, message, sizeof(message)-1, 0, (struct sockaddr*)&client_addr, &addr_len);
        
        if(bytes_received){
            message[bytes_received] = '\0';
            message[strcspn(message, "\n")] = 0;
            printf("%s\n", message);
        }
    }

    close(client_socket);
    return 0;

}




