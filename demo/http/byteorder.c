#include <arpa/inet.h>
#include <stdio.h>

void show_bytes(char *label, void *p, int n)
{
    unsigned char *b = p;

    printf("%-30s", label);
    for (int i = 0; i < n; i++)
        printf(" %02x", b[i]);
    printf("\n");
}

int main(void)
{
    unsigned short port = 8080;
    unsigned short net_port = htons(port);

    printf("8080 in hex is 0x%04x: a big byte 1f and a small byte 90\n\n", port);
    show_bytes("8080 as your CPU stores it:", &port, sizeof port);
    show_bytes("8080 after htons():", &net_port, sizeof net_port);

    printf("\nYour CPU stores the small byte first (little endian).\n");
    printf("The network wants the big byte first (big endian).\n");
    printf("htons = host to network short. Forget it and your server\n");
    printf("would listen on port %d instead of 8080.\n\n", net_port);

    struct in_addr ip;
    inet_pton(AF_INET, "127.0.0.1", &ip);
    show_bytes("\"127.0.0.1\" after inet_pton():", &ip, sizeof ip);
    printf("inet_pton turns the text form of an address into these 4 bytes.\n");
    return 0;
}
