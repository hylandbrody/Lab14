/**********************************************
*  Filename: TCP Server.c
*  Description: Basic TCP comms
*  Author: Brody Hyland
*  Date: 12/7/2026
*  Note: gcc -o Server Server.c
*        ./Client
*        ./Server
***********************************************/  
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/ip.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <time.h>

// define some constants 
#define MAX 256
#define SERVER_HOST "localhost"
#define SERVER_IP "127.0.0.1"//"192.168.193.167" //"127.0.0.1" $hostname -I
#define BUFLEN 256
#define SERVER_PORT 1234

char line[BUFLEN];
struct sockaddr_in server_addr, client_addr;
int mysock, csock, r, n;
socklen_t len;

int server_init();
void log_transaction(int account_number, char action, double amount, double balance);

struct Account
{
    int account_number;
    double balance;
} ;

int main (void)
{
  char command[50];
  char response[MAX];
  int account_number;
  double amount;
  struct Account accounts[100];
  int num_accounts = 0;
  int account_index;

  server_init();
  while (1) //Try to accept a client request
  {
    printf("server: accepting new connection ...\n");
    len = sizeof(client_addr);
    csock = accept(mysock, (struct sockaddr *)&client_addr, &len);
    if (csock < 0)
    {
      printf("server accept error \n");
    }
    printf("server accepted a client connection from \n");
    //printf("Client: IP= %s port=%d", inet_ntoa(client_addr.sin_addr.s_addr), ntohs(client_addr.sin_port));
    printf("Client: IP= %s port=%d \n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
  
  while(1)
  {
    //n = read(csock, line, MAX);
    n = recvfrom(csock, line, MAX - 1, 0, NULL, NULL);
    if (n <= 0)
    {
      printf("server client died, server loops\n");
      close(csock);
      break;
    }

    line[n] = '\0'; // null terminate the string
    // show the string
      printf("server read %s\n", line);

      // separate account number, command, and amount
      amount = 0;
      command[0] = '\0';
      if (sscanf(line, "%d %49s %lf", &account_number, command, &amount) < 2)
      {
          printf("Invalid or empty request received\n");
          continue;
      }
      account_index = -1;

      for (int i = 0; i < num_accounts; i++)
      {
          if (accounts[i].account_number == account_number)
          {
              account_index = i;
              break;
          }
      }

      if (account_index == -1)
      {
          if (num_accounts < 100)
          {
              account_index = num_accounts;

              accounts[account_index].account_number = account_number;
              accounts[account_index].balance = 1000.00;

              num_accounts++;

              printf("New account created: %d\n", account_number);
          }
          else
          {
              sprintf(response, "Maximum number of accounts reached.");
              sendto(csock, response, strlen(response) + 1, 0,
                    (struct sockaddr *)&client_addr, sizeof(client_addr));
              continue;
          }
      }
      // process banking command
      bzero(response, MAX);

    if (strcmp(command, "withdraw") == 0)
    {
        printf("server: withdraw command received\n");

        if (amount > 0 && amount <= accounts[account_index].balance)
        {
            accounts[account_index].balance = accounts[account_index].balance - amount;
            sprintf(response, "Withdrawal successful. Balance: $%.2f", accounts[account_index].balance);
            log_transaction(account_number, 'W', amount, accounts[account_index].balance);
        }
        else
        {
            sprintf(response, "Insufficient funds.");
        }
    }
    else if (strcmp(command, "deposit") == 0)
    {
        printf("server: deposit command received\n");

        if (amount > 0)
        {
            accounts[account_index].balance = accounts[account_index].balance + amount;
            sprintf(response, "Deposit successful. Balance: $%.2f", accounts[account_index].balance);
            log_transaction(account_number, 'D', amount,accounts[account_index].balance);
        }
        else
        {
            sprintf(response, "Invalid deposit amount.");
        }
    }
    else if (strcmp(command, "balance") == 0)
    {
        printf("server: balance command received\n");

        sprintf(response, "Current balance: $%.2f", accounts[account_index].balance);
    }
    else if (strcmp(command, "exit") == 0)
    {
        printf("server: exit command received\n");

        sprintf(response, "Goodbye!");

        sendto(csock, response, strlen(response) + 1, 0, (struct sockaddr *)&client_addr, sizeof(client_addr));

        close(csock);
        close(mysock);
        printf("server: connection closed, exiting\n");
        exit(0);
    }
    else
    {
        sprintf(response, "Unknown command.");
    }

    // send response to client
    n = sendto(csock, response, strlen(response) + 1, 0, (struct sockaddr *)&client_addr, sizeof(client_addr));

    printf("server wrote %s\n", response);
  }
  }
  return 0;
}

int server_init()
{
  printf("create stream socket\n");
  mysock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
  if (mysock < 0)
  {
    printf("socket call failed\n");
  }
  printf("fill server address with host IP and Port number\n");
  server_addr.sin_family = AF_INET;
  //inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);
  server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
  server_addr.sin_port = htons(SERVER_PORT);
  printf("bind the socket");
  r = bind(mysock, (struct sockaddr*)&server_addr, sizeof(server_addr));
  if (r<0)
  {
    printf("bind failed\n");
  }
  printf("server is listening  ...\n");
  listen(mysock, 5); // queue length of 5
  printf("server init done\n");
  return 0;
}
void log_transaction(int account_number, char action, double amount, double balance)
{
    FILE *fp;
    time_t now;
    struct tm *timeinfo;
    char timestamp[30];

    fp = fopen("transactions.txt", "a");

    if (fp == NULL)
    {
        printf("Error opening transaction log\n");
        return;
    }

    now = time(NULL);
    timeinfo = localtime(&now);

    strftime(timestamp, sizeof(timestamp),
             "%m/%d/%Y %H:%M:%S", timeinfo);

    fprintf(fp, "%s | Account: %d | Action: %c | Amount: $%.2f | Balance: $%.2f\n",
            timestamp, account_number, action, amount, balance);

    fclose(fp);
}