# editor: the pieces a terminal text editor needs

Run from the `demo/` folder after `make`, in a real terminal window (not piped).

## input.c: normal ("cooked") input

```
./out/editor/input
```

- You type, but the program gets nothing until you press Enter.
- Your letters show up even though the program never prints them: the terminal echoes them.
- An editor can't work like this, because it needs each key as it's pressed.

## noecho.c: turning off echo and line mode

```
./out/editor/noecho
```

- `tcgetattr` reads the terminal settings and `tcsetattr` changes them.
- Turning off `ECHO` hides keys; turning off `ICANON` delivers each key immediately.
- `atexit(restore_terminal)` puts the settings back when the program ends. Without it, your terminal stays broken after you quit (if that happens, type `reset` and press Enter).
- `&= ~(ECHO | ICANON)` turns off just those two bits and leaves the rest alone.

Try: remove the `atexit` line, run it, press q, then type in your terminal.

## raw.c: full raw mode, and what keys really are

```
./out/editor/raw
```

- Now Ctrl-C and Ctrl-Z don't stop the program; they arrive as bytes 3 and 26.
- Ctrl plus a letter is the letter's code with only the low 5 bits kept, which is what `CTRL_KEY(k)` does. Enter arrives as 13, which is the same as Ctrl-M.
- An arrow key is three bytes: 27 (ESC), `[`, then `A`/`B`/`C`/`D`.
- `OPOST` is off, so `\n` no longer goes back to the start of the line. That's why every printf uses `\r\n`.

Try: press each arrow, Home, End, Delete and Page Up, and write down their bytes. Your editor will need them.

## escape.c: drawing on the screen

```
./out/editor/escape
```

- Sending ESC `[` plus a command controls the terminal: `2J` clears the screen, `H` moves the cursor, `m` sets colors.
- `ESC[row;colH` puts the cursor anywhere. An editor redraws the screen this way.

Try: draw a box of `#` around the screen edges using cursor moves.

## winsize.c: how big the screen is

```
./out/editor/winsize
```

- `ioctl(..., TIOCGWINSZ, ...)` fills a struct with the rows and columns.

Try: resize the window and run it again.

## abuf.c: build the screen in memory, write once

```
./out/editor/abuf
```

- `ab_append` is the grow-with-realloc pattern from `basics/malloc.c`, used for text.
- The whole screen goes out in one `write()`, so the user never sees half-drawn frames.

## readfile.c: loading a file into lines

```
./out/editor/readfile editor/readfile.c
```

- `getline` reads one line at a time and grows its own buffer.
- Each line becomes a `struct row` with its own malloc'd text, so an edit only touches one line.

Try: run it on a big file such as `/etc/services` and count the lines with `wc -l` to compare.

## cursor.c: everything above, working together

```
./out/editor/cursor
```

- Raw mode, window size, the append buffer, escape codes and key reading in one loop: draw, read key, update, repeat.
- The status bar uses `ESC[7m` (inverted colors).
- `\x1b[?25l` hides the cursor while drawing and `\x1b[?25h` shows it again.

Try: add Home and End keys (look up their bytes with `raw`). Then load a file with the `readfile` code and draw its lines instead of `~`. At that point you have a file viewer.

## save.c: writing lines back to a file

```
./out/editor/save
cat out/saved.txt
```

- `"w"` empties the file before writing.
- The data may not reach the disk until `fclose`, so check its return value.

## In your ctexteditor

The order to build it in: raw mode, then drawing `~` rows, then moving the cursor, then opening a file, scrolling, inserting characters, saving, and finally a status bar. Each step reuses one demo from this folder.
