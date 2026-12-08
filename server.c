/**********************************************
* Filename: server.c
* Description: Banking Server
* Author: James F. Connelly
**********************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 1234
#define NUM_ACCOUNTS 3

typedef struct {
    int account;
    char action[20];
    double amount;

} transaction_t;

typedef struct {
    int account;
    double balance;

} account_t;

account_t accounts[NUM_ACCOUNTS] = 
{
    {1001, 500.0},
    {1002, 1000.0},
    {1003, 250.0}
};

double find_balance(int account){
    for(int i = 0; i < NUM_ACCOUNTS; i++) {
        if(accounts[i].account == account) {
            return accounts[i].balance;
        }
    }

    return -1;
}

int find_account(int account){
    for(int i = 0; i < NUM_ACCOUNTS; i++){
        if(accounts[i].account == account) {
            return i;
        }
    }

    return -1;
}

void log_transaction(transaction_t t, double ending_balance) {
    FILE *fp;

    fp = fopen("transactions.log", "a");

    if(fp == NULL) return;
    time_t now = time(NULL);

    fprintf(fp, "%sAccount:%d Action:%s Amount:%.2f Balance:%.2f\n", ctime(&now), t.account, t.action, t.amount, ending_balance);

    fclose(fp);
}

int main(){
    int server_sock;
    int client_sock;

    struct sockaddr_in server;
    struct sockaddr_in client;

    socklen_t len;

    transaction_t trans;

    char response[256];

    server_sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    bind(server_sock, (struct sockaddr *)&server, sizeof(server));

    listen(server_sock, 5);

    printf("Server listening on port %d\n", PORT);
    len = sizeof(client);

    client_sock = accept(server_sock, (struct sockaddr *)&client, &len);

    printf("Client connected\n");

    while(1) {
        int n;

        n = recv(client_sock, &trans, sizeof(trans), 0);

        if(n <= 0) break;

        if(strcmp(trans.action, "exit") == 0) {
            printf("Exit received\n");
            break;
        }

        int index =
            find_account(trans.account);

        if(index == -1) {
            strcpy(response,
                   "Invalid account");

            send(client_sock,
                 response,
                 sizeof(response),
                 0);

            continue;
        }

        if(strcmp(trans.action, "deposit") == 0) {
            accounts[index].balance += trans.amount;

            sprintf(response, "Deposit Accepted. New Balance = %.2f", accounts[index].balance);
        } else if(strcmp(trans.action, "withdraw") == 0) {
            if(accounts[index].balance >= trans.amount) {
                accounts[index].balance -= trans.amount;

                sprintf(response, "Withdrawal Accepted. New Balance = %.2f", accounts[index].balance);
            } else {
                strcpy(response, "Insufficient Funds");
            }
        } else if(strcmp(trans.action, "balance") == 0) {
            sprintf(response, "Current Balance = %.2f", accounts[index].balance);
        } else { 
            strcpy(response, "Invalid Action");
        }

        log_transaction( trans, accounts[index].balance);

        send(client_sock, response, sizeof(response), 0);
    }

    close(client_sock);
    close(server_sock);

    return 0;
}