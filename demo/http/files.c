#include <netinet/in.h>
#include <signal.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <unistd.h>

#define PORT 8080

void send_text(int fd, char *status, char *message)
{
    char response[512];
    int n = snprintf(response, sizeof response,
                     "HTTP/1.1 %s\r\n"
                     "Content-Type: text/plain\r\n"
                     "Content-Length: %zu\r\n"
                     "Connection: close\r\n"
                     "\r\n"
                     "%s",
                     status, strlen(message), message);
    send(fd, response, n, 0);
}

char *content_type(char *path)
{
    char *dot = strrchr(path, '.');
    if (dot == NULL)
        return "application/octet-stream";
    if (strcmp(dot, ".html") == 0)
        return "text/html";
    if (strcmp(dot, ".css") == 0)
        return "text/css";
    if (strcmp(dot, ".js") == 0)
        return "text/javascript";
    if (strcmp(dot, ".png") == 0)
        return "image/png";
    if (strcmp(dot, ".txt") == 0 || strcmp(dot, ".c") == 0 || strcmp(dot, ".md") == 0)
        return "text/plain";
    return "application/octet-stream";
}

void handle(int client_fd, char *root)
{
    char request[4096];
    ssize_t n = recv(client_fd, request, sizeof request - 1, 0);
    if (n <= 0)
        return;
    request[n] = '\0';

    char method[16];
    char path[256];
    if (sscanf(request, "%15s %255s", method, path) != 2) {
        send_text(client_fd, "400 Bad Request", "could not read the request line\n");
        return;
    }

    char *query = strchr(path, '?');
    if (query != NULL)
        *query = '\0';
    if (strcmp(path, "/") == 0)
        strcpy(path, "/index.html");

    printf("%s %s", method, path);

    if (strcmp(method, "GET") != 0) {
        printf("  -> 405\n");
        send_text(client_fd, "405 Method Not Allowed", "only GET is supported\n");
        return;
    }
    if (strstr(path, "..") != NULL) {
        printf("  -> 403 (tried to climb out of the folder)\n");
        send_text(client_fd, "403 Forbidden", "no .. allowed in paths\n");
        return;
    }

    char full[512];
    snprintf(full, sizeof full, "%s%s", root, path);

    struct stat info;
    if (stat(full, &info) != 0 || !S_ISREG(info.st_mode)) {
        printf("  -> 404\n");
        send_text(client_fd, "404 Not Found", "no such file\n");
        return;
    }

    FILE *fp = fopen(full, "rb");
    if (fp == NULL) {
        printf("  -> 500\n");
        send_text(client_fd, "500 Internal Server Error", "could not open the file\n");
        return;
    }

    char header[256];
    int header_len = snprintf(header, sizeof header,
                              "HTTP/1.1 200 OK\r\n"
                              "Content-Type: %s\r\n"
                              "Content-Length: %lld\r\n"
                              "Connection: close\r\n"
                              "\r\n",
                              content_type(full), (long long)info.st_size);
    send(client_fd, header, header_len, 0);

    char chunk[4096];
    size_t got;
    while ((got = fread(chunk, 1, sizeof chunk, fp)) > 0)
        send(client_fd, chunk, got, 0);
    fclose(fp);

    printf("  -> 200, %lld bytes from %s\n", (long long)info.st_size, full);
}

int main(int argc, char **argv)
{
    char *root = ".";
    if (argc > 1)
        root = argv[1];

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

    printf("Serving files from \"%s\" on port %d. Try:\n", root, PORT);
    printf("  curl -i localhost:%d/http/files.c\n", PORT);
    printf("  curl -i localhost:%d/nope.txt\n", PORT);
    printf("Ctrl-C stops the server.\n\n");
    fflush(stdout);

    while (1) {
        int client_fd = accept(server_fd, NULL, NULL);
        if (client_fd == -1) {
            perror("accept");
            continue;
        }
        handle(client_fd, root);
        fflush(stdout);
        close(client_fd);
    }
}
