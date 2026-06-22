#include <string.h>
#include <sys/socket.h>
#include <stdio.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <stdlib.h>

int server_port = 0;


int main(){

server_port = 12000;
int server_socket = socket(AF_INET, SOCK_DGRAM, 0);
if(server_socket <= 0){
    perror("server socket failed\n");
    exit(EXIT_FAILURE);
}

struct sockaddr_in server_addr;
memset(&server_addr, 0, sizeof(server_addr));

server_addr.sin_family = AF_INET;
server_addr.sin_port = htons(server_port);
if(inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0){
        perror("invalid ip address\n");
        close(server_socket);
        exit(EXIT_FAILURE);
}

if(bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0){
    perror("server failed\n");
    exit(EXIT_FAILURE);
}
printf("The server is ready to receive\n");

int isDone = 0;
char buffer[1024];
struct sockaddr_in client_addr;
socklen_t client_len = sizeof(client_addr);
while(!isDone){
    ssize_t bytes_received = recvfrom(server_socket, buffer, sizeof(buffer)-1, 0, (struct sockaddr*)&client_addr, &client_len);
    printf("Entry: %s\n", buffer);
    if(bytes_received > 0){
        buffer[bytes_received] = '\0';
        buffer[strcspn(buffer, "\n")] = 0;

        if(strcmp(buffer, "exit") == 0){
            printf("Received exit command. Exitting client...\n");
            isDone = 1;
            continue;
        }
        int length = strlen(buffer);

        char response_msg[1024];
        snprintf(response_msg, sizeof(response_msg), "This word has %d characters.\n", length);
        sendto(server_socket, response_msg, strlen(response_msg), 0, (struct sockaddr*)&client_addr, client_len);
    }
}
close(server_socket);

}

