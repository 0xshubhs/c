# demo: small programs that each show one idea

Each `.c` file here is short and teaches one thing. Run it, read what it prints,
then change something and run it again. The explanations are in the output and
in each folder's README.

| Folder | Read it before working on |
|---|---|
| `basics/` | anything: pointers, strings, malloc, structs |
| `shell/` | `cshell/`: argv, strtok, fork, exec, wait, cd |
| `editor/` | `ctexteditor/`: raw mode, keys, escape codes, files |
| `http/` | `chttpsocker/`: bytes, sockets, HTTP requests and replies |

Go in this order: `basics` first, then whichever project you are on.

## Build and run

From this `demo/` folder:

```
make                        builds every demo into out/
./out/basics/addresses      runs one
make clean                  deletes the built programs
```

`make` only rebuilds files you changed. To build one file by hand instead:

```
clang -Wall -Wextra basics/addresses.c -o out/addresses
```

Always keep `-Wall -Wextra` on: the warnings point at real mistakes.

## How to learn from a demo

1. Read the code first and guess what it will print.
2. Run it. Where your guess was wrong is the part to learn.
3. Do the "try" changes in the folder README. Break things on purpose.
4. Look up each new function with `man`, e.g. `man 2 fork`, `man 3 strtok`.
   Read the RETURN VALUE part first.
5. Then write the same idea yourself in your project, without copying.
