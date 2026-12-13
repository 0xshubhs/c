// ======================================================================
// ctexteditor starter: the plan, function by function
// ======================================================================
// Every function below already exists, but only prints a [todo] line.
// Fill them in one at a time, in this order, and run after each step:
//   1. enable_raw_mode     keys arrive one by one, Ctrl-Q quits
//   2. get_window_size     real screen size
//   3. draw_screen         a column of ~
//   4. read_key, move_cursor   arrows move the cursor
//   5. open_file           the file's lines on screen
//   6. scrolling           inside draw_screen and move_cursor
//   7. status bar          inside draw_screen
//   8. insert_char         typing adds letters
//   9. save_file           Ctrl-S writes the file
// When a function really works, delete its todo(...) line.
// ======================================================================

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>

// CTRL_KEY('q') turns a letter into the byte you get from Ctrl + that
// letter. The terminal sends Ctrl+letter as the letter's code with only
// the low 5 bits kept, and & 0x1f does exactly that.
// See it live: demo/editor/raw.c
#define CTRL_KEY(k) ((k) & 0x1f)

// WHY start at 1000: read_key returns an int. Normal keys are 0..255, so
// numbers from 1000 up can never be confused with a real letter.
// enum just gives names to numbers: ARROW_RIGHT is 1001, and so on.
enum keys {
    ARROW_LEFT = 1000,
    ARROW_RIGHT,
    ARROW_UP,
    ARROW_DOWN
};

// One line of the file.
//   text: a malloc'd string WITHOUT the '\n' at the end
//   len:  how many chars are in text (not counting '\0')
// WHY keep len: you will change lines a lot; strlen every time is slow
// and easy to get wrong once the line is being edited.
struct row {
    char *text;
    int len;
};

// Everything the editor knows, in one place.
//   cx, cy        cursor position IN THE FILE (column, line), from 0
//   row_offset    which file line is shown at the top of the screen
//   screen_rows   how many lines fit for text (status bar not included)
//   screen_cols   how wide the screen is
//   numrows       how many lines the file has
//   rows          the lines: an array of struct row, from malloc/realloc
//   filename      what to save to (NULL if no file was given)
//   dirty         1 if there are unsaved changes, 0 after saving
//   original      the terminal settings from before raw mode
// WHY one global E: almost every function needs the cursor, the rows or
// the screen size. Passing them all around as arguments gets messy fast.
struct editor {
    int cx;
    int cy;
    int row_offset;
    int screen_rows;
    int screen_cols;
    int numrows;
    struct row *rows;
    char *filename;
    int dirty;
    struct termios original;
};

struct editor E;

// Prints which function is not written yet and where to look.
// It uses \r\n because once raw mode is on, \n alone no longer goes back
// to the start of the line.
void todo(const char *name, const char *hint)
{
    fprintf(stderr, "[todo] %-18s %s\r\n", name, hint);
}

// ----------------------------------------------------------------------
// 1. enable_raw_mode
// ----------------------------------------------------------------------
// WHY: by default the terminal holds your typing until Enter, prints
// every key by itself, and turns Ctrl-C into "kill the program". An
// editor needs every key the moment it is pressed, and needs to draw the
// screen itself.
//
// HOW:
//   - tcgetattr(STDIN_FILENO, &E.original) reads the current settings.
//     If it returns -1, print an error with perror and exit.
//   - Register a function with atexit() that calls
//     tcsetattr(STDIN_FILENO, TCSAFLUSH, &E.original).
//     WHY: without it your terminal stays broken after the editor quits
//     (if that happens while testing, type: reset).
//     Write that function above this one, e.g. disable_raw_mode(void).
//   - Make a copy: struct termios raw = E.original;
//   - Turn flags OFF with  raw.c_xflag &= ~(FLAG | FLAG);
//       c_iflag: BRKINT ICRNL INPCK ISTRIP IXON
//         (IXON frees Ctrl-S and Ctrl-Q, ICRNL makes Enter arrive as 13)
//       c_oflag: OPOST
//         (from now on, write \r\n yourself)
//       c_lflag: ECHO ICANON IEXTEN ISIG
//         (no echo, no waiting for Enter, Ctrl-C/Ctrl-Z arrive as bytes)
//   - Turn one flag ON with  raw.c_cflag |= CS8;
//   - raw.c_cc[VMIN] = 0 and raw.c_cc[VTIME] = 1
//       read() then waits at most 0.1 s and may return 0 bytes.
//       WHY: read_key needs this to tell a lone ESC from an arrow key.
//   - tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) applies it.
//
// TEST: run it, press keys: nothing is echoed; Ctrl-Q quits; afterwards
// your terminal types normally again.
// Demo: demo/editor/raw.c (and noecho.c for the gentle version)
// ----------------------------------------------------------------------
void enable_raw_mode(void)
{
    todo("enable_raw_mode", "save E.original, turn on raw mode, restore it at exit: demo/editor/raw.c");
}

// ----------------------------------------------------------------------
// 2. get_window_size
// ----------------------------------------------------------------------
// WHY: you have to know how many lines fit before you can draw them, and
// where the bottom of the screen is for the status bar.
//
// HOW:
//   - Declare a struct winsize ws;
//   - ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) fills it.
//   - If ioctl returns -1 or ws.ws_col is 0, return -1 (failure).
//   - Otherwise *rows = ws.ws_row; *cols = ws.ws_col; return 0.
//     WHY pointers: a function can only return one value, but you need
//     two. So main passes the addresses of E.screen_rows and
//     E.screen_cols, and you write into them (demo/basics/swap.c).
//
// TEST: print E.screen_rows and E.screen_cols once in main, resize the
// window, run again.
// Demo: demo/editor/winsize.c
// ----------------------------------------------------------------------
int get_window_size(int *rows, int *cols)
{
    todo("get_window_size", "fill rows and cols with ioctl TIOCGWINSZ: demo/editor/winsize.c");
    *rows = 24;
    *cols = 80;
    return 0;
}

// ----------------------------------------------------------------------
// 4a. read_key
// ----------------------------------------------------------------------
// WHY: one key is not always one byte. An arrow key arrives as THREE
// bytes: 27 (ESC), '[', then 'A' up, 'B' down, 'C' right, 'D' left.
// read_key hides that, so the rest of the editor just gets ARROW_UP.
//
// HOW:
//   - Loop on read(STDIN_FILENO, &c, 1) until it returns 1.
//     (With VTIME = 1 it returns 0 every 0.1 s when nothing is pressed.)
//   - If c is not 27, return c. Done, a normal key.
//   - If it is 27, try to read two more bytes into seq[0] and seq[1].
//     If either read gets nothing, the user really pressed ESC alone:
//     return 27.
//   - If seq[0] is '[', switch on seq[1] and return ARROW_UP / DOWN /
//     RIGHT / LEFT.
//   - Anything else: return 27.
//
// The stub below returns Ctrl-Q so the starter quits right away instead
// of spinning in the main loop.
// Demo: demo/editor/cursor.c (read_key), demo/editor/raw.c to see bytes
// ----------------------------------------------------------------------
int read_key(void)
{
    todo("read_key", "wait for one key, turn ESC [ A..D into ARROW_*: demo/editor/cursor.c");
    return CTRL_KEY('q');
}

// ----------------------------------------------------------------------
// 5. open_file
// ----------------------------------------------------------------------
// WHY: the editor works on lines, so the file is loaded as an array of
// struct row, one malloc'd string per line. Then typing on one line only
// touches that one line.
//
// HOW:
//   - E.filename = filename; (save_file needs it later)
//   - fopen(filename, "r"). If it fails: start with an empty file, that
//     is fine (the user may be creating a new file), so just return.
//   - Loop with getline(&line, &cap, fp) until it returns -1.
//       line and cap start as NULL and 0; getline mallocs and grows it.
//       It returns the length, INCLUDING the '\n' at the end.
//   - For each line:
//       strip '\n' and '\r' from the end by making len smaller
//       realloc E.rows to E.numrows + 1 rows
//       at = E.numrows
//       E.rows[at].text = malloc(len + 1), memcpy len chars, add '\0'
//       E.rows[at].len = len
//       E.numrows++
//   - free(line) once at the end (getline reused it each time), fclose.
//
// TEST: before draw_screen is done, just printf each row and exit.
// Demo: demo/editor/readfile.c (this is nearly the whole thing)
// ----------------------------------------------------------------------
void open_file(char *filename)
{
    todo("open_file", "load every line into E.rows with getline: demo/editor/readfile.c");
    E.filename = filename;
}

// ----------------------------------------------------------------------
// 3, 6, 7. draw_screen
// ----------------------------------------------------------------------
// WHY build it in memory: many small write() calls make the screen
// flicker while it redraws. Collect everything in one growing buffer
// (struct abuf + ab_append, copy them from the demo), then ONE write().
//
// HOW, step 3 (just ~):
//   - Append "\x1b[?25l" (hide cursor) and "\x1b[H" (cursor to top left).
//   - For y from 0 to E.screen_rows - 1:
//       append "~", then "\x1b[K" (erase rest of the line), then "\r\n".
//   - Append "\x1b[H" again, then "\x1b[?25h" (show cursor).
//   - write(STDOUT_FILENO, ab.data, ab.len); free(ab.data).
//
// HOW, step 5 (show the file):
//   - For each screen line y, the file line is  file_row = y + E.row_offset.
//   - If file_row < E.numrows: append E.rows[file_row].text, but at most
//     E.screen_cols chars (cut long lines so they don't wrap).
//   - Else: append "~".
//
// HOW, step 6 (scrolling): do this at the START of draw_screen:
//   - If E.cy < E.row_offset, the cursor went above the screen:
//     E.row_offset = E.cy.
//   - If E.cy >= E.row_offset + E.screen_rows, it went below:
//     E.row_offset = E.cy - E.screen_rows + 1.
//
// HOW, step 7 (status bar), after the text lines:
//   - Append "\x1b[7m" (inverted colors).
//   - snprintf a line like: "file.txt - 42 lines (modified)  12/42"
//     using E.filename (or "[No Name]"), E.numrows, E.dirty, E.cy + 1.
//   - Append it, pad with spaces up to E.screen_cols, append "\x1b[0m".
//   - main already did E.screen_rows -= 1 to leave room for this line.
//
// Last, put the real cursor where E.cx/E.cy are:
//   snprintf "\x1b[%d;%dH" with (E.cy - E.row_offset) + 1 and E.cx + 1.
//   The + 1 is because the terminal counts from 1, your variables from 0.
//
// Demo: demo/editor/abuf.c, demo/editor/cursor.c, demo/editor/escape.c
// ----------------------------------------------------------------------
void draw_screen(void)
{
    todo("draw_screen", "rows from E.row_offset, ~ past the end, status bar, one write: demo/editor/abuf.c + cursor.c");
}

// ----------------------------------------------------------------------
// 4b, 6. move_cursor
// ----------------------------------------------------------------------
// WHY a function: every arrow must keep the cursor inside the text, and
// it's easier to get that right in one place.
//
// HOW:
//   - switch (key):
//       ARROW_LEFT:  if E.cx > 0, E.cx--
//       ARROW_RIGHT: if E.cy < E.numrows and E.cx < E.rows[E.cy].len,
//                    E.cx++
//       ARROW_UP:    if E.cy > 0, E.cy--
//       ARROW_DOWN:  if E.cy < E.numrows - 1, E.cy++
//   - After the switch, "snap" cx: moving from a long line to a short
//     one can leave cx past the end. If E.cx > E.rows[E.cy].len,
//     set E.cx = E.rows[E.cy].len.
//     Careful: only touch E.rows[E.cy] when E.cy < E.numrows, or you
//     read past the end of the array (crash) on an empty file.
//   - Scrolling is handled in draw_screen; you only move E.cy here.
//
// Before open_file works there are no rows, so at first just clamp to
// the screen like demo/editor/cursor.c does, then switch to the file.
// Demo: demo/editor/cursor.c
// ----------------------------------------------------------------------
void move_cursor(int key)
{
    todo("move_cursor", "change E.cx / E.cy, stay inside the text, scroll E.row_offset: demo/editor/cursor.c");
    (void)key;
}

// ----------------------------------------------------------------------
// 8. insert_char
// ----------------------------------------------------------------------
// WHY it is tricky: a row's text is a fixed malloc'd block. To put a
// letter in the middle you need one more byte, and everything after the
// cursor has to shift right by one.
//
// HOW:
//   - If E.cy == E.numrows (cursor on the line after the last one), add
//     an empty row first: realloc E.rows, new text = malloc(1) holding
//     just '\0', len 0, E.numrows++.
//   - struct row *r = &E.rows[E.cy];
//   - r->text = realloc(r->text, r->len + 2);
//       + 2 = the new letter + the '\0'
//   - memmove(&r->text[E.cx + 1], &r->text[E.cx], r->len - E.cx + 1);
//       WHY memmove, not memcpy: the source and destination overlap,
//       and only memmove handles that safely. The + 1 moves the '\0' too.
//   - r->text[E.cx] = c;  r->len++;  E.cx++;  E.dirty = 1;
//
// TEST: type in the middle of a line; the rest should slide right.
// Then do Backspace the same way in reverse (memmove left, len--).
// ----------------------------------------------------------------------
void insert_char(int c)
{
    todo("insert_char", "grow E.rows[E.cy].text by 1 with realloc, memmove the rest right, set E.dirty = 1");
    (void)c;
}

// ----------------------------------------------------------------------
// 9. save_file
// ----------------------------------------------------------------------
// WHY rows need a '\n' each: you stripped them in open_file, so put them
// back now or the whole file becomes one line.
//
// HOW:
//   - If E.filename is NULL, there is nowhere to save: return (later you
//     can ask the user for a name in the status bar).
//   - fopen(E.filename, "w"). "w" empties the file first, so a file that
//     got shorter doesn't keep old text at the end.
//     If it fails, show the error (perror for now) and return.
//   - For every row: fwrite(text, 1, len, fp) or fprintf "%s\n".
//   - fclose(fp). Check it: the data may only reach the disk here.
//   - E.dirty = 0.
//
// TEST: edit, Ctrl-S, quit, cat the file.
// Demo: demo/editor/save.c
// ----------------------------------------------------------------------
void save_file(void)
{
    todo("save_file", "write every row plus '\\n' to E.filename, then E.dirty = 0: demo/editor/save.c");
}

// ----------------------------------------------------------------------
// process_key: already written, read it
// ----------------------------------------------------------------------
// One key in, one action out. This is the editor's "brain":
//   Ctrl-Q quits (exit runs the atexit function, restoring the terminal),
//   Ctrl-S saves, arrows move, a printable letter is inserted.
// isprint() is true for normal visible characters, so control keys you
// haven't handled yet are ignored instead of inserted as garbage.
// Later add: Backspace (127), Enter (13), Home, End, Page Up/Down.
// ----------------------------------------------------------------------
void process_key(void)
{
    int key = read_key();

    switch (key) {
    case CTRL_KEY('q'):
        exit(0);
        break;
    case CTRL_KEY('s'):
        save_file();
        break;
    case ARROW_LEFT:
    case ARROW_RIGHT:
    case ARROW_UP:
    case ARROW_DOWN:
        move_cursor(key);
        break;
    default:
        if (isprint(key))
            insert_char(key);
        break;
    }
}

// ----------------------------------------------------------------------
// main: already written, read it
// ----------------------------------------------------------------------
// Every editor is the same loop:  draw the screen, wait for a key,
// change the state, repeat. The loop never ends by itself; only Ctrl-Q
// (exit) stops it.
// E.screen_rows -= 1 keeps the bottom line free for the status bar.
// ----------------------------------------------------------------------
int main(int argc, char **argv)
{
    enable_raw_mode();

    E.cx = 0;
    E.cy = 0;
    E.row_offset = 0;
    E.numrows = 0;
    E.rows = NULL;
    E.filename = NULL;
    E.dirty = 0;
    if (get_window_size(&E.screen_rows, &E.screen_cols) == -1) {
        fprintf(stderr, "could not get the window size\n");
        return 1;
    }
    E.screen_rows -= 1;

    if (argc > 1)
        open_file(argv[1]);

    while (1) {
        draw_screen();
        process_key();
    }
}
