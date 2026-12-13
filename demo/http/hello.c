#include <netinet/in.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080

int main(void)
{
    signal(SIGPIPE, SIG_IGN);

    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        return 1;
    }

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
    if (listen(server_fd, 10) == -1) {
        perror("listen");
        return 1;
    }

    printf("Open  http://localhost:%d/anything  in your browser, or run  curl -i localhost:%d/hi\n", PORT, PORT);
    printf("Ctrl-C stops the server.\n\n");
    fflush(stdout);

    int visits = 0;
    while (1) {
        int client_fd = accept(server_fd, NULL, NULL);
        if (client_fd == -1) {
            perror("accept");
            continue;
        }
        visits++;

        char request[4096];
        ssize_t n = recv(client_fd, request, sizeof request - 1, 0);
        if (n <= 0) {
            close(client_fd);
            continue;
        }
        request[n] = '\0';

        char method[16] = "?";
        char path[256] = "?";
        sscanf(request, "%15s %255s", method, path);
        printf("request #%d: %s %s\n", visits, method, path);
        fflush(stdout);

        char body[512];
        int body_len = snprintf(body, sizeof body,
                                "<h1>Hello from C</h1><p>You asked for <b>%s</b>. This is visit #%d.</p>\n",
                                path, visits);

        char header[256];
        int header_len = snprintf(header, sizeof header,
                                  "HTTP/1.1 200 OK\r\n"
                                  "Content-Type: text/html\r\n"
                                  "Content-Length: %d\r\n"
                                  "Connection: close\r\n"
                                  "\r\n",
                                  body_len);

        send(client_fd, header, header_len, 0);
        send(client_fd, body, body_len, 0);
        close(client_fd);
    }
}
