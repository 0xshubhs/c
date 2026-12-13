#include <stdio.h>
#include <string.h>

int main(void)
{
    char request[] =
        "GET /index.html HTTP/1.1\r\n"
        "Host: localhost:8080\r\n"
        "User-Agent: curl/8.5.0\r\n"
        "Accept: text/html\r\n"
        "\r\n";

    printf("This is what a browser or curl actually sends. \\r\\n made visible:\n\n");
    for (char *c = request; *c != '\0'; c++) {
        if (*c == '\r')
            printf("\\r");
        else if (*c == '\n')
            printf("\\n\n");
        else
            putchar(*c);
    }

    char method[16];
    char path[256];
    char version[16];
    if (sscanf(request, "%15s %255s %15s", method, path, version) != 3) {
        printf("bad request line\n");
        return 1;
    }
    printf("\nfirst line, split on spaces with sscanf:\n");
    printf("  method  = %s\n", method);
    printf("  path    = %s\n", path);
    printf("  version = %s\n", version);

    printf("\nheaders, each line is   Name: value\n");
    char *line = strstr(request, "\r\n") + 2;
    while (strncmp(line, "\r\n", 2) != 0) {
        char *end = strstr(line, "\r\n");
        char *colon = memchr(line, ':', end - line);
        if (colon != NULL) {
            int name_len = colon - line;
            char *value = colon + 2;
            int value_len = end - value;
            printf("  name = %-12.*s value = %.*s\n", name_len, line, value_len, value);
        }
        line = end + 2;
    }

    printf("\nAn empty line (\\r\\n right after \\r\\n) marks the end of the headers.\n");
    printf("The server only needs method and path to decide what to send back.\n");
    return 0;
}
