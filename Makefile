CC = gcc
CFLAGS = -Wall -Wextra

all: Client Server

Client: TCP_Client2.c
	$(CC) $(CFLAGS) -o Client TCP_Client2.c

Server: TCP_Server2.c
	$(CC) $(CFLAGS) -o Server TCP_Server2.c

clean:
	rm -f Client Server *.o