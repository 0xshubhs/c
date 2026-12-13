# basics: how C memory works

Run from the `demo/` folder after `make`.

## addresses.c: what a pointer is

```
./out/basics/addresses
```

- Every variable lives at an address. `&age` gives that address.
- `int *p` is a variable that holds an address. `*p` means "go there and read".
- `*p = 99` writes through the pointer, so `age` changes.
- The pointer is 8 bytes and the int is 4: an address is a different thing from the value it points at.

Try: make `p` point at a second variable `int other = 5;` with `p = &other;` and print `*p` again.

## swap.c: why functions take pointers

```
./out/basics/swap
```

- C passes copies. `swap_copies` swaps its own copies, so `x` and `y` don't change.
- `swap_real` gets addresses, so it can change the originals.
- This is why `scanf("%d", &n)` needs the `&`, and why `waitpid(pid, &status, 0)` does too.

Try: remove the `&` in `swap_real(&x, &y)` and read the compiler warning.

## strings.c: a string is letters plus a '\0'

```
./out/basics/strings
```

- A string is a row of `char` bytes ending in `'\0'` (code 0).
- `word` (no star) is the address of the first letter. Print it with `%s`.
- `*word` is just the first letter. Print it with `%c`.
- `printf` stops at the first `'\0'`, which is how `strtok` splits words.

Try: print `word` with `%c`, or `*word` with `%s`, and read the warning. Then see what happens when you run it anyway.

## malloc.c: memory that grows

```
./out/basics/malloc
```

- `malloc` gives memory that lives until you `free` it, unlike local variables.
- When it's full, `realloc` makes it bigger. Sometimes it moves the block (new address), and it always keeps the old values.
- Your `shsh_read_line` and `shsh_parseline` both use this exact pattern.

Try: start `capacity` at 1, then at 100, and watch how many times it grows.

## strlist.c: char ** and the list of words

```
./out/basics/strlist
```

- `char *args[]` is a list of addresses, each pointing to a word, ending in `NULL`.
- `p`, `*p`, `**p` are three different things: the whole list, the first word, the first letter.
- Each `*` goes one level down. This is the fix for `args = *shsh_parseline(line)`.

Try: print `p[2][0]`. Then remove the `NULL` from the list and run it: the loop runs past the end, and it may crash or print garbage.

## funcptr.c: a function's address in a variable

```
./out/basics/funcptr
```

- A function has an address too, and you can store it in a variable.
- `int (*actions[])(char **)` is a list of functions. Read it inside out: a list `[]` of pointers `*` to functions taking `(char **)` and returning `int`.
- Finding a name in `names[]` and calling `actions[i](args)` is how your shell will run `cd`, `help` and `exit`.

Try: add a third command `"shout"` that prints `args[1]` in capitals.

## structs.c: grouping values

```
./out/basics/structs
```

- `struct line` holds a length and a text pointer together.
- Use a dot for a struct variable (`first.length`) and an arrow for a pointer to one (`p->length`).
- An array of structs from `malloc` is how an editor stores the lines of a file.

Try: add an `int number;` field and give every line its line number.
