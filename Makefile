CC = gcc
CFLAGS = -g -Wall -I./include

$(shell mkdir -p bin)

all: tcp_server tcp_client udp_server http_server

tcp_server: src/tcp/server.c
	$(CC) $(CFLAGS) -o bin/$@ $<

tcp_client: src/tcp/client.c
	$(CC) $(CFLAGS) -o bin/$@ $<

udp_server: src/udp/server.c
	$(CC) $(CFLAGS) -o bin/$@ $<

http_server: src/http/server.c
	$(CC) $(CFLAGS) -o bin/$@ $<

.PHONY: clean
clean:
	rm -f bin/*
