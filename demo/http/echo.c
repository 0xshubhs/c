#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080

int main(void)
{
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        return 1;
    }
    printf("1. socket()  gave file descriptor %d. A socket is a file you read and write.\n", server_fd);

    int yes = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes);

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof addr);
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    if (bind(server_fd, (struct sockaddr *)&addr, sizeof addr) == -1) {
        perror("bind");
        return 1;
    }
    printf("2. bind()    claimed 127.0.0.1:%d (only this computer can connect)\n", PORT);

    if (listen(server_fd, 5) == -1) {
        perror("listen");
        return 1;
    }
    printf("3. listen()  ready. In another terminal run:   nc localhost %d\n", PORT);
    fflush(stdout);

    struct sockaddr_in client;
    socklen_t client_len = sizeof client;
    int client_fd = accept(server_fd, (struct sockaddr *)&client, &client_len);
    if (client_fd == -1) {
        perror("accept");
        return 1;
    }

    char ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &client.sin_addr, ip, sizeof ip);
    printf("4. accept()  a client connected from %s:%d and got its own fd %d\n",
           ip, ntohs(client.sin_port), client_fd);
    printf("   type lines in the nc window. Press Ctrl-C there to hang up.\n");

    char buf[1024];
    ssize_t n;
    while ((n = recv(client_fd, buf, sizeof buf, 0)) > 0) {
        printf("   recv() got %zd bytes: %.*s", n, (int)n, buf);
        if (buf[n - 1] != '\n')
            printf("\n");
        send(client_fd, "echo: ", 6, 0);
        send(client_fd, buf, n, 0);
    }

    printf("5. recv() returned %zd: 0 means the client hung up\n", n);
    close(client_fd);
    close(server_fd);
    return 0;
}
