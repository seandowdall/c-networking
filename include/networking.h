#ifndef NETWORKING_H
#define NETWORKING_H

#include <cstddef>
#include <sys/_types/_ssize_t.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <stddef.h>

#define NETWORKING_ERROR -1

struct socket {
  int sockfd;
  struct sockaddr_in addr;
};

struct socket *socket_create(int type);
int socket_bind(struct socket *sock, const char *ip, int port);
int socket_listen(struct socket *sock, int backlog);
int socket_accept(struct socket *sock, struct sockaddr_in *client_addr);
ssize_t socket_read(struct socket *sock, void *buf, size_t len);
ssize_t socket_write(struct socket *sock, const void *buf, size_t len);
void socket_close(struct socket *sock);

#endif
