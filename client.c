/**********************************************
* Filename: client.c
* Description: Banking Client
* Author: James F. Connelly
**********************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 1234

typedef struct {
    int account;
    char action[20];
    double amount;

} transaction_t;

int main(){
    int sock;
    struct sockaddr_in server;
    transaction_t trans;
    char response[256];

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if(connect(sock, (struct sockaddr*)&server, sizeof(server)) < 0) {
        perror("connect");
        return 1;
    }

    while(1){
        printf("\nAccount Number: ");
        scanf("%d", &trans.account);

        printf("Action (deposit/withdraw/balance/exit): ");
        scanf("%s", trans.action);

        if(strcmp(trans.action, "exit") == 0){
            send(sock, &trans, sizeof(trans), 0);

            break;
        }

        if(strcmp(trans.action, "balance") != 0) {
            printf("Amount: ");
            scanf("%lf", &trans.amount);
        } else {
            trans.amount = 0;
        }

        send(sock, &trans, sizeof(trans), 0);

        recv(sock, response, sizeof(response), 0);

        printf("SERVER: %s\n", response);
    }

    close(sock);

    return 0;
}
