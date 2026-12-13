# chttpsocker

- `main.c`: the default file, almost empty. Write your server here.
- `starter.c`: the skeleton. Every function exists but only prints a `[todo]` line saying what it should do and which demo shows how.

```
make                 builds out/main and out/starter
./out/main
./out/starter        prints the todo list
```

Copy `starter.c` into `main.c` and fill in one function at a time, or write `main.c` from nothing and look at `starter.c` when you're stuck.

## Order to build it in

Test after every step with `curl -i localhost:8080/` in a second terminal.

| Step | Function | You'll see | Demo |
|---|---|---|---|
| 1 | `create_server` | "serving . on localhost:8080", and curl connects | `demo/http/echo.c` |
| 2 | `read_request` | the raw request printed when you add a `printf` | `demo/http/hello.c` |
| 3 | `parse_request` | `GET /` printed for every request | `demo/http/parse.c` |
| 4 | `send_response` | curl gets a real `HTTP/1.1` reply (try it from `serve_file` with a fixed body) | `demo/http/hello.c` |
| 5 | `serve_file` | your files come back, missing ones give 404, `..` gives 403 | `demo/http/files.c` |

After that:
- **Content types:** pick `Content-Type` from the file extension, so browsers show HTML and images properly.
- **Folders:** when the path is a folder, serve its `index.html`.
- **More than one client:** `fork` after `accept`, so one slow client doesn't block everyone. You know `fork` from `demo/shell/run.c`. The child handles the client and exits; the parent closes its copy of `client_fd` and goes back to `accept`. Add `signal(SIGCHLD, SIG_IGN)` at the start of `main` so finished children don't pile up as zombies.

The server binds to 127.0.0.1, so only your own computer can reach it. Keep it that way while learning.
