#include <asm-generic/socket.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>

#define BUF_LEN 1024

int main(){
    struct addrinfo hints, *res;
    int status;

    memset(&hints, 0, sizeof(struct addrinfo));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    if((status = getaddrinfo(NULL, "8080", &hints, &res)) < 0){
        perror("address info error");
        exit(1);
    }

    int sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if(sock_fd < 0){
        perror("socket error");
        exit(1);
    }

    int enable = 1;
    setsockopt(sock_fd, SOL_SOCKET, SO_REUSEADDR, &enable, sizeof(int));

    if(bind(sock_fd, res->ai_addr, res->ai_addrlen) < 0){
        perror("bind error");
        exit(1);
    }

    if(listen(sock_fd, 4) < 0){
        perror("listen error");
        exit(1);
    }

    printf("Listening on port 8080..\n");

    struct sockaddr_in their_addr;
    socklen_t their_len;

    int new_conn = accept(sock_fd, (struct sockaddr*) &their_addr, &their_len);
    if(new_conn < 0){
        perror("new connection error");
        exit(1);
    }

    char buf[BUF_LEN];
    int bytes_read;

    while((bytes_read = recv(new_conn, buf, BUF_LEN, 0)) > 0){
        printf("%s", buf);
    }

    return 0;
}
