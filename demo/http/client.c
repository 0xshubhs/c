#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080

int main(int argc, char **argv)
{
    char *message = "hello server\n";
    if (argc > 1)
        message = argv[1];

    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd == -1) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof addr);
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);

    if (connect(fd, (struct sockaddr *)&addr, sizeof addr) == -1) {
        perror("connect (is a server running on port 8080?)");
        return 1;
    }
    printf("connect() worked. The client side only needs socket() and connect().\n");

    send(fd, message, strlen(message), 0);
    printf("sent %zu bytes: %s", strlen(message), message);
    if (message[strlen(message) - 1] != '\n')
        printf("\n");

    shutdown(fd, SHUT_WR);
    printf("shutdown(SHUT_WR) told the server: I am done sending.\n\n");

    char reply[4096];
    ssize_t n;
    int calls = 0;
    while ((n = recv(fd, reply, sizeof reply - 1, 0)) > 0) {
        calls++;
        reply[n] = '\0';
        printf("recv() call %d got %zd bytes: \"%s\"\n", calls, n, reply);
    }

    printf("\nrecv() returned 0: the server closed the connection.\n");
    printf("TCP is a stream, not messages: one reply can arrive in several pieces,\n");
    printf("so always keep calling recv() until it returns 0.\n");
    close(fd);
    return 0;
}
