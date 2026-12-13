# http: from bytes to a web server

Run from the `demo/` folder after `make`. The servers use port 8080 and only
accept connections from your own computer (127.0.0.1). Stop a server with Ctrl-C.
Beej's guide (`bgnet_a4_c_2.pdf` in the repo root) explains all of this in detail.

## byteorder.c: why htons exists

```
./out/http/byteorder
```

- Your CPU stores numbers with the small byte first, and the network wants the big byte first.
- `htons` and `htonl` flip them for the network, and `ntohs` and `ntohl` flip them back.
- Without `htons`, your server would listen on port 36895 instead of 8080.

## resolve.c: turning a name into an address

```
./out/http/resolve
./out/http/resolve example.com
```

- `getaddrinfo` turns a host name into addresses and gives back a linked list.
- You walk the list with `p = p->ai_next` until `NULL`.

## echo.c: the five steps of every TCP server

```
./out/http/echo
```

Then in a second terminal: `nc localhost 8080`, and type lines.

- The steps: `socket`, `bind` (claim the port), `listen`, `accept` (wait for a client), then `recv`/`send`.
- `accept` returns a new file descriptor just for that client.
- `recv` returning 0 means the client hung up.

Try: run it twice at the same time. The second one fails at `bind` because the port is taken.

## client.c: the other side

```
./out/http/echo        (in one terminal)
./out/http/client "hi there"
```

- A client only needs `socket` and `connect`.
- One reply came back in two `recv` calls. TCP is a stream, not separate messages, so keep calling `recv` until it returns 0.

## parse.c: what an HTTP request looks like

```
./out/http/parse
```

- A request is plain text: a request line, header lines, then an empty line.
- Every line ends with `\r\n`.
- The method and path are all a simple server needs.

## hello.c: a real web server

```
./out/http/hello
```

Open `http://localhost:8080/anything` in your browser, or run `curl -i localhost:8080/hi`.

- A response is a status line, headers, an empty line, then the body.
- `Content-Length` must equal the body's exact byte count.
- `signal(SIGPIPE, SIG_IGN)` stops the server from dying when a browser hangs up early.

Notice: the path is pasted into the HTML as-is. Visit `/<b>x</b>` and the tag gets rendered. A real server must escape `<` and `>` first (look up "XSS").

## files.c: serving files from a folder

```
./out/http/files
curl -i localhost:8080/http/files.c
curl -i localhost:8080/nope.txt
curl -i --path-as-is localhost:8080/../../.bashrc
```

- The URL path becomes a file path inside the folder.
- `stat` gives the file's size for `Content-Length` and tells a file apart from a folder.
- Status codes: 200 found, 404 missing, 403 forbidden, 405 wrong method.
- Any path containing `..` is refused. Without that check, anyone could read any file on your computer.

Try: create `index.html` in `demo/` and open `http://localhost:8080/`.

## In your chttpsocker

Start from `echo.c`'s five steps, then parse the request like `parse.c`, then answer it like `hello.c`, then serve files like `files.c`. After that, handle more than one client at a time (look up `fork` per connection, which you already know from the shell demos, or `poll`).
