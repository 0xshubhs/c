# shell: everything cshell needs, one piece at a time

Run from the `demo/` folder after `make`. Go in this order.

## argv.c: the list every program receives

```
./out/shell/argv hello world 42
```

- `argv` is a `char **`: a list of words ending in `NULL`, the same shape as your `args`.
- When your shell runs `ls -l`, `ls` receives `{"ls", "-l", NULL}` as its argv.

Try: `./out/shell/argv "two words" one` and notice that the quotes kept two words together. Your shell's `strtok` will not do that.

## strtok.c: how a line gets cut into words

```
./out/shell/strtok
```

- Before and after show the real bytes. `strtok` writes `'\0'` over each space.
- The words are not copied. Each one points into the original line.
- That's why you `free(args)` first and `free(line)` second, and never use args after freeing line.

Try: change the delimiter `" "` to `"-"` and predict the words before running it.

## fork.c: one process becomes two

```
./out/shell/fork
```

- `before fork` prints once and `after fork` prints twice.
- The two copies run the same code. Only the return value of `fork()` differs: the child gets 0 and the parent gets the child's pid.
- `sleep(1)` keeps the parent alive so the output stays tidy. `run.c` does this properly with `waitpid`.

Try: remove `fflush(stdout)` and run `./out/shell/fork | cat`. `before fork` now prints twice, because the unprinted text was still in memory when it got copied. Always flush before forking.

## child.c: telling the two copies apart

```
./out/shell/child
```

- `if (pid == 0)` is the child's branch and `else` is the parent's.
- `getppid()` in the child prints the parent's pid: it matches.
- `number` ends up 15 in one process and 1000 in the other: after fork, each has its own memory.

Try: run it several times and watch whether CHILD or PARENT prints first. Nothing guarantees the order.

## exec.c: replacing yourself with another program

```
./out/shell/exec
```

- After a successful `execvp`, the program is gone and `ls` runs in its place, with the same pid.
- The `still here?` line never prints when it works.

Try: change `"ls"` to `"nosuchcmd"`. Now `execvp` fails, returns, and `still here?` prints. That's why the child in your shell must call `exit` after a failed `execvp`; otherwise you'd have two shells.

## run.c: fork + exec + wait, which is your shsh_launch

```
./out/shell/run ls -l /tmp
./out/shell/run nosuchcmd
./out/shell/run sh -c "exit 3"
```

- `char **args = argv + 1;` skips argv[0], and what's left is still a list ending in `NULL`. You never handle the words one by one: the whole list goes to `execvp(args[0], args)`.
- The child runs the command and the parent waits with `waitpid`, then reads how the child ended.
- `WIFEXITED`/`WEXITSTATUS` give the exit code: 0 means success, anything else means failure. The `sh -c "exit 3"` example shows 3.

Try: `./out/shell/run sleep 30`, then run `kill -9 <child pid>` in another terminal. The parent will report the signal instead of an exit code.

## cd.c: why cd has to be a builtin

```
./out/shell/cd
```

- The child changes directory, then exits, and the parent hasn't moved.
- When the parent calls `chdir` itself, it does move.
- So `cd` can't be run with fork + exec. Your shell must run it directly. The same goes for `exit`.

Try: `./out/shell/run cd /tmp` and see what `execvp` says. There's no `cd` program to run.

## In your cshell

Once these make sense: `shsh_launch` is `run.c` with the list coming from `shsh_parseline`, and `shsh_execute` checks the builtins table (like `basics/funcptr.c`) before calling `shsh_launch`.
