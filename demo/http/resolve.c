#include <arpa/inet.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>

int main(int argc, char **argv)
{
    char *host = "localhost";
    if (argc > 1)
        host = argv[1];

    struct addrinfo hints;
    struct addrinfo *results;

    memset(&hints, 0, sizeof hints);
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    int err = getaddrinfo(host, "80", &hints, &results);
    if (err != 0) {
        fprintf(stderr, "getaddrinfo: %s\n", gai_strerror(err));
        return 1;
    }

    printf("getaddrinfo(\"%s\") found:\n", host);
    for (struct addrinfo *p = results; p != NULL; p = p->ai_next) {
        char ip[INET6_ADDRSTRLEN];
        void *addr;
        char *kind;

        if (p->ai_family == AF_INET) {
            addr = &((struct sockaddr_in *)p->ai_addr)->sin_addr;
            kind = "IPv4";
        } else {
            addr = &((struct sockaddr_in6 *)p->ai_addr)->sin6_addr;
            kind = "IPv6";
        }
        inet_ntop(p->ai_family, addr, ip, sizeof ip);
        printf("  %s  %s\n", kind, ip);
    }

    printf("\nresults is a linked list: each item's ai_next points to the next one,\n");
    printf("and the last one's ai_next is NULL. Same \"stop at NULL\" idea as argv.\n");
    freeaddrinfo(results);
    return 0;
}
