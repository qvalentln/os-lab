#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#define PORT 5000
#define SERVER_IP "127.0.0.1"
#define BUF_SIZE 1024

int main(void) {
    int sockfd;
    struct sockaddr_in serv_addr;
    char send_buf[BUF_SIZE];
    char recv_buf[BUF_SIZE];

    // TCP socket create
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    // server address config
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr) <= 0) {
        perror("invalid IP address");
        close(sockfd);
        exit(1);
    }

    // server conn
    printf("Se încearcă conectarea la %s:%d...\n", SERVER_IP, PORT);
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("conn");
        close(sockfd);
        exit(1);
    }
    printf("successful conn! type!! (ctrl+d to exit)\n");

    // send / receive loop
    while (1) {

        fgets(send_buf, sizeof(send_buf), stdin);

        ssize_t sent_bytes = send(sockfd, send_buf, strlen(send_buf), 0);
        if (sent_bytes < 0) {
            perror("send");
            break;
        }

        // receive from server
        ssize_t recv_bytes = recv(sockfd, recv_buf, BUF_SIZE - 1, 0);
        if (recv_bytes < 0) {
            perror("err recv");
            break;
        } else if (recv_bytes == 0) {
            printf("\nclosed conn.\n");
            break;
        }

        recv_buf[recv_bytes] = '\0'; // add null chr
        printf("Server echo: %s", recv_buf);
    }

    // close socket
    printf("client close...\n");
    close(sockfd);
    return 0;
}
