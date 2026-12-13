# ctexteditor

- `main.c`: the default file, almost empty. Write your editor here.
- `starter.c`: the skeleton. Every function exists but only prints a `[todo]` line saying what it should do and which demo shows how.

```
make                        builds out/main and out/starter
./out/main file.txt
./out/starter file.txt      prints the todo list
```

Two ways to use it: copy `starter.c` into `main.c` and fill in one function at a time, or write `main.c` from nothing and only look at `starter.c` when you're stuck. Either way, the `[todo]` lines shrink as you go.

## Order to build it in

Run the editor after every step. Each step should work before you start the next.

| Step | Function | You'll see | Demo |
|---|---|---|---|
| 1 | `enable_raw_mode` | keys arrive one at a time; Ctrl-Q quits; terminal is fine after | `demo/editor/raw.c` |
| 2 | `get_window_size` | real rows and columns instead of 24 x 80 | `demo/editor/winsize.c` |
| 3 | `draw_screen` (only `~` rows) | a column of `~` down the left | `demo/editor/abuf.c` |
| 4 | `read_key` + `move_cursor` | arrows move the cursor | `demo/editor/cursor.c` |
| 5 | `open_file` | the file's lines on screen instead of `~` | `demo/editor/readfile.c` |
| 6 | scrolling in `draw_screen` / `move_cursor` | moving past the bottom scrolls with `E.row_offset` | none: draw rows starting at `E.row_offset` |
| 7 | status bar in `draw_screen` | file name, line number, "modified" when `E.dirty` | `demo/editor/cursor.c` |
| 8 | `insert_char` | typing adds letters | none: `realloc` the row, `memmove` the rest right |
| 9 | `save_file` | Ctrl-S writes the file | `demo/editor/save.c` |

After that: Backspace (step 8 in reverse), Enter (split one row into two), and asking "quit without saving?" when `E.dirty` is set.

`E` is one global `struct editor` holding all the editor's state, so every function can reach the cursor, the rows and the screen size.
