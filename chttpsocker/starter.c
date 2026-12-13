// ======================================================================
// chttpsocker starter: the plan, function by function
// ======================================================================
// A web server is a loop:
//   wait for a client -> read its request -> work out what it wants
//   -> send back a response -> hang up -> wait for the next one.
// Every function below already exists, but only prints a [todo] line.
// Fill them in this order, testing after each with, in a 2nd terminal:
//   curl -i localhost:8080/
//   1. create_server     curl connects (even if it gets no answer)
//   2. read_request      you can print what curl sent
//   3. parse_request     the server prints "GET /"
//   4. send_response     curl gets a real HTTP reply
//   5. serve_file        your files come back, 404 for missing ones
// When a function really works, delete its todo(...) line.
// ======================================================================

#include <netinet/in.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <unistd.h>

// PORT: the number clients connect to (localhost:8080).
// ROOT: the folder files are served from. "." means the folder you run
// the server in, so "/notes.txt" is looked up as "./notes.txt".
#define PORT 8080
#define ROOT "."

// The first line of every request is   METHOD PATH VERSION
//   e.g.  GET /index.html HTTP/1.1
// parse_request fills these three. They are fixed-size arrays, so when
// you read into them you must limit the length (see parse_request).
struct request {
    char method[16];
    char path[256];
    char version[16];
};

void todo(const char *name, const char *hint)
{
    fprintf(stderr, "[todo] %-15s %s\n", name, hint);
}

// ----------------------------------------------------------------------
// 1. create_server
// ----------------------------------------------------------------------
// WHY: before anyone can connect, the server has to ask the kernel for a
// socket, claim a port number on it, and say it is ready for clients.
// A socket is a file descriptor (an int), just like an open file: you
// read from it and write to it.
//
// HOW:
//   - fd = socket(AF_INET, SOCK_STREAM, 0)
//       AF_INET = IPv4, SOCK_STREAM = TCP. -1 means failure: perror,
//       return -1.
//   - int yes = 1; setsockopt(fd, SOL_SOCKET, SO_REUSEADDR, &yes, sizeof yes)
//       WHY: without it, after you stop and restart the server, bind
//       fails with "Address already in use" for about a minute.
//   - struct sockaddr_in addr; memset it to 0, then:
//       addr.sin_family = AF_INET
//       addr.sin_port = htons(port)
//         htons flips the bytes to network order (demo/http/byteorder.c).
//         Forget it and you listen on the wrong port.
//       addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK)
//         127.0.0.1: only your own computer can connect. Keep it that
//         way while learning.
//   - bind(fd, (struct sockaddr *)&addr, sizeof addr)
//       The cast is needed because bind accepts many address types.
//       -1: perror("bind"), return -1. (Usually: port already taken.)
//   - listen(fd, 10)
//       10 = how many clients may wait in line before accept takes them.
//   - return fd.
//
// TEST: run it; it should print "serving ..." and sit waiting. curl will
// connect and hang (nothing answers yet). That is progress.
// Demo: demo/http/echo.c (steps 1 to 3 are exactly this)
// ----------------------------------------------------------------------
int create_server(int port)
{
    todo("create_server", "socket, setsockopt SO_REUSEADDR, bind 127.0.0.1:port, listen, return the fd: demo/http/echo.c");
    (void)port;
    return -1;
}

// ----------------------------------------------------------------------
// 2. read_request
// ----------------------------------------------------------------------
// WHY: the request arrives as plain text bytes on client_fd. You need
// them in a buffer, ending in '\0', so string functions can work on it.
//
// HOW:
//   - n = recv(client_fd, buf, size - 1, 0)
//       size - 1 leaves one byte free for the '\0'.
//       n > 0: that many bytes arrived. n == 0: the client hung up.
//       n == -1: error.
//   - If n > 0: buf[n] = '\0'.
//   - return n.
//
// Good enough for now: one recv usually holds a whole small request.
// A real server keeps calling recv until it has seen "\r\n\r\n" (the end
// of the headers), because TCP may deliver it in pieces
// (demo/http/client.c shows a reply arriving in 2 pieces).
//
// TEST: in handle_client, printf("%s", raw) after reading, then curl.
// Demo: demo/http/hello.c
// ----------------------------------------------------------------------
int read_request(int client_fd, char *buf, int size)
{
    todo("read_request", "recv into buf, add '\\0' at the end, return the byte count: demo/http/hello.c");
    (void)client_fd;
    (void)buf;
    (void)size;
    return -1;
}

// ----------------------------------------------------------------------
// 3. parse_request
// ----------------------------------------------------------------------
// WHY: the server only needs the first line to decide what to send:
// the method (GET) and the path (/index.html).
//
// HOW:
//   - sscanf(raw, "%15s %255s %15s", req->method, req->path, req->version)
//       %s reads one word (up to a space). The numbers are the array
//       sizes minus 1. WHY: without them, a long path from a client
//       would write past the end of the array: a classic security bug.
//   - sscanf returns how many it filled. If it is not 3, return -1.
//   - Cut off a query string: "/page?x=1" should become "/page".
//       strchr(req->path, '?') finds it; write '\0' there.
//   - If the path is exactly "/", replace it with "/index.html"
//     (strcmp to check, strcpy to replace; it fits, 256 is plenty).
//   - return 0.
//
// TEST: handle_client already prints method and path. curl a few paths.
// Demo: demo/http/parse.c
// ----------------------------------------------------------------------
int parse_request(char *raw, struct request *req)
{
    todo("parse_request", "sscanf the first line into req, return 0 if all 3 parts were found: demo/http/parse.c");
    (void)raw;
    (void)req;
    return -1;
}

// ----------------------------------------------------------------------
// 4. send_response
// ----------------------------------------------------------------------
// WHY: the client expects an exact format, or it shows an error:
//   HTTP/1.1 200 OK\r\n                <- status line
//   Content-Type: text/html\r\n        <- headers, one per line
//   Content-Length: 72\r\n
//   Connection: close\r\n
//   \r\n                               <- empty line = headers are over
//   ...the body bytes...
//
// HOW:
//   - char header[512]; header_len = snprintf(header, sizeof header,
//     "HTTP/1.1 %s\r\nContent-Type: %s\r\nContent-Length: %d\r\n"
//     "Connection: close\r\n\r\n", status, type, body_len)
//       snprintf returns how many chars it wrote: that is header_len.
//   - send(client_fd, header, header_len, 0)
//   - send(client_fd, body, body_len, 0)
//       WHY body_len and not strlen(body): a file such as an image can
//       contain 0 bytes, and strlen would stop at the first one.
//       Content-Length must equal the exact number of body bytes, or the
//       browser waits forever or cuts the page off.
//
// TEST: temporarily make serve_file call
//   send_response(client_fd, "200 OK", "text/plain", "hi\n", 3)
// and curl should print "hi".
// Demo: demo/http/hello.c
// ----------------------------------------------------------------------
void send_response(int client_fd, char *status, char *type, char *body, int body_len)
{
    todo("send_response", "status line, Content-Type, Content-Length, blank line, then body: demo/http/hello.c");
    (void)client_fd;
    (void)status;
    (void)type;
    (void)body;
    (void)body_len;
}

// ----------------------------------------------------------------------
// 5. serve_file
// ----------------------------------------------------------------------
// WHY: this is what makes it a file server: the URL path becomes a file
// path inside ROOT, and the file's bytes become the body.
//
// HOW, in this order (each check returns early with an error response):
//   - If req->method is not "GET" (strcmp != 0):
//       send_response 405 "Method Not Allowed".
//   - If req->path contains ".." (strstr != NULL):
//       send_response 403 "Forbidden".
//       WHY: "/../../etc/passwd" would climb out of ROOT and let anyone
//       read any file on your computer. Never skip this check.
//   - Build the real path: snprintf(full, sizeof full, "%s%s", ROOT,
//     req->path)  ->  "./index.html"
//   - struct stat info; if stat(full, &info) != 0, or
//     !S_ISREG(info.st_mode) (not a normal file, e.g. a folder):
//       send_response 404 "Not Found".
//   - Read the file: fopen(full, "rb"), malloc(info.st_size) bytes,
//     fread them, fclose.
//       info.st_size is the file size: exactly your Content-Length.
//   - Pick the type from the extension (strrchr(full, '.')):
//       .html text/html, .css text/css, .js text/javascript,
//       .png image/png, .txt text/plain, anything else
//       application/octet-stream.
//   - send_response(client_fd, "200 OK", type, data, info.st_size),
//     then free(data).
//
// Bigger files: instead of malloc for the whole file, send the header
// yourself and then fread/send in 4096-byte chunks (demo/http/files.c).
//
// TEST: put an index.html next to the server, open localhost:8080 in a
// browser. curl a missing file (404) and
//   curl --path-as-is localhost:8080/../x   (403).
// Demo: demo/http/files.c
// ----------------------------------------------------------------------
void serve_file(int client_fd, struct request *req)
{
    todo("serve_file", "only GET, refuse \"..\", stat ROOT + path, 404 if missing, send the bytes: demo/http/files.c");
    (void)client_fd;
    (void)req;
}

// ----------------------------------------------------------------------
// handle_client: already written, read it
// ----------------------------------------------------------------------
// One client, start to finish: read the request, parse it, answer.
// If the request makes no sense, answer 400 instead of crashing.
// raw is 8192 bytes on the stack: enough for normal requests.
// main closes client_fd afterwards, so this function never does.
// ----------------------------------------------------------------------
void handle_client(int client_fd)
{
    char raw[8192];
    struct request req;

    if (read_request(client_fd, raw, sizeof raw) <= 0)
        return;

    if (parse_request(raw, &req) != 0) {
        char *msg = "bad request\n";
        send_response(client_fd, "400 Bad Request", "text/plain", msg, strlen(msg));
        return;
    }

    printf("%s %s\n", req.method, req.path);
    serve_file(client_fd, &req);
}

// ----------------------------------------------------------------------
// main: already written, read it
// ----------------------------------------------------------------------
// signal(SIGPIPE, SIG_IGN): if a browser hangs up while you are still
// sending, the kernel would kill the whole server with SIGPIPE. Ignoring
// it makes send() just return -1 instead.
//
// accept() waits until a client connects, then returns a NEW fd for
// that one client. server_fd keeps listening for the next.
// close(client_fd) hangs up; skipping it leaks one fd per request until
// the server runs out.
//
// Later: handle several clients at once by fork()ing after accept. The
// child calls handle_client and exits; the parent closes its copy of
// client_fd and loops. Add signal(SIGCHLD, SIG_IGN) so finished children
// don't stay as zombies. (fork: demo/shell/run.c)
// ----------------------------------------------------------------------
int main(void)
{
    signal(SIGPIPE, SIG_IGN);

    int server_fd = create_server(PORT);
    if (server_fd == -1) {
        fprintf(stderr, "no server yet: write create_server first\n");
        return 1;
    }
    printf("serving %s on localhost:%d\n", ROOT, PORT);

    while (1) {
        int client_fd = accept(server_fd, NULL, NULL);
        if (client_fd == -1) {
            perror("accept");
            continue;
        }
        handle_client(client_fd);
        close(client_fd);
    }
}
