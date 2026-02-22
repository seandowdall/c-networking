#include <stdio.h>
#include <netinet/in.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUF_SIZE 1024
#define PORT 8080

int main(void) {
    int sock_fd;
    struct sockaddr_in addr;
    char buf[BUF_SIZE];
    ssize_t n;

    // 1. Socket
    sock_fd = socket(PF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) {
        perror("socket");
        return 1;
    }

    // 2. Connect
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = PF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock_fd, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
        perror("connect");
        return 1;
    }

    printf("Connected to server\n");

    // 3. Send and receive loop
    while (fgets(buf, sizeof(buf), stdin) != NULL) {
        ssize_t len = strlen(buf);

        write(sock_fd, buf, len);

        n = read(sock_fd, buf, sizeof(buf));
        if (n <= 0) break;

        printf("Echo: %.*s", (int)n, buf);
    }

    // 4. Close
    close(sock_fd);
    return 0;
}
