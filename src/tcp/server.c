#include <stdio.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define BUF_SIZE 1024
#define PORT 8080

int main(void) {

  int server_fd, client_fd;
  struct sockaddr_in addr;
  char buf[BUF_SIZE];
  ssize_t n;

  // 1. Socket
  server_fd = socket(PF_INET, SOCK_STREAM, 0);
  if(server_fd < 0){
    perror("socket");
    return 1;
  }

  int opt = 1;
  setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));


  // 2. Bind
  memset(&addr, 0, sizeof(addr));
  addr.sin_addr.s_addr = INADDR_ANY;
  addr.sin_family = PF_INET;
  addr.sin_port = htons(PORT);

  if(bind(server_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0){
    perror("bind");
    return 1;
  }

  // 3. Listen
  if(listen(server_fd, 0) < 0){
    perror("listen");
    return 1;
  }

  printf("Listening on 127.0.0.1:%d\n", PORT);

  // 4. Accept
  socklen_t addr_size = sizeof(addr);
  client_fd = accept(server_fd, (struct sockaddr *)&addr, &addr_size);
  if(client_fd < 0){
    perror("accept");
    return 1;
  }

  printf("Client connected\n");

  // 5. Read and Write loop (echo server)
  while((n = read(client_fd, buf, sizeof(buf))) > 0){
    write(client_fd, buf, n);
  }

  // 6. Close
  close(client_fd);
  close(server_fd);

  return 0;
}
