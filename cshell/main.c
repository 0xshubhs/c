#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

char *builtin_fns[] = {
    "cd",
    "help",
    "exit",
};

#define SHSH_RL_BUFSIZE 1024          // no ';' at the end of a #define
char *shsh_read_line(void) {          // (void) = takes no arguments even if we dont put void here it would still be void 
int bufsize = SHSH_RL_BUFSIZE;      // a number: how many bytes we have
  int position = 0;                   // the next free slot in the buffer

  // WAS: *buffer = malloc(bufsize);
  // WRONG: no type, and *buffer means "the first char inside buffer",
  // not the pointer itself. You declare the pointer like this:
  char *buffer = malloc(bufsize);

  // WAS: missing. malloc returns NULL if it can't get memory.
  if (buffer == NULL) {
    fprintf(stderr, "shsh: allocation error\n");
    exit(EXIT_FAILURE);
  }

  while (1) {
    // WAS: char buffer = getchar();
    // WRONG 1: same name as the pointer, so it hides your real buffer.
    // WRONG 2: char can't safely hold EOF. getchar returns int.
    int c = getchar();

    if (c == '\n' || c == EOF) {
      buffer[position] = '\0';        // mark the end of the string
      return buffer;                  // the caller frees it later
    }

    // WAS: buffer[position] = buffer;
    // WRONG: put the character you read into the slot.
    buffer[position] = c;
    position++;

    if (position >= bufsize) {
      // WAS: missing. Without this, realloc gets the same size,
      // nothing grows, and you write past the end.
      bufsize *= 2;

      // WAS: buffer = realloc(buffer, bufsize);
      // Mostly right, but if realloc fails it returns NULL and you lose
      // the old address. Save the result in a temp variable first.
      char *tmp = realloc(buffer, bufsize);
      if (tmp == NULL) {
        free(buffer);
        fprintf(stderr, "shsh: allocation error\n");
        exit(EXIT_FAILURE);
      }
      buffer = tmp;
    }
  }

  // WAS: free(*bufsize); return *buffer;
  // REMOVED:
  // - never runs, because the loop only ends through the return above
  // - free needs a pointer, and bufsize is an int
  // - freeing here would destroy the string you're returning
  // - *buffer is one char, not the whole string
}


  #define SHSH_TOK_BUFSIZE 64 
  #define SHSH_TOK_DELIMiTORS " \t\r\n\a"

  char **shsh_parseline(char *args) {
    int bufsize = SHSH_TOK_BUFSIZE;
    int position = 0; 
    char **tokens = malloc(bufsize*sizeof(char *));

    char *token;

    if(tokens == NULL ){
      fprintf(stderr, "shsh : allocation error\n " );
      exit(EXIT_FAILURE);
    }

    token = strtok(args , SHSH_TOK_DELIMiTORS);
    while (token != NULL) {
      tokens[position] = token;
      position++;

      if (position >= bufsize){
        bufsize *=2 ;
        char **tmp = realloc(tokens , bufsize*sizeof(char *));
        if (tmp == NULL) {
          free(tokens);
          fprintf(stderr, "shsh : allocation error\n ");

          exit(EXIT_FAILURE);
        }
        tokens = tmp;
      }

      token = strtok(NULL , SHSH_TOK_DELIMiTORS );

    }
    tokens[position] = NULL;
    return tokens;
  }

  int shshlaunch(){

  }


 char *shsh_executethisshit(char *args) {
    pid_t pid = fork();

    printf("pid for args %s is %d\n", args, (int)pid);

    return args;
}

// ======================================================================
// EXECUTE: the plan, in three pieces
// ======================================================================
// After parsing you have args = {"ls", "-l", "/tmp", NULL}.
// Executing means one of two things:
//   a) args[0] is a builtin (cd, help, exit): the shell does it itself.
//   b) anything else: start that program and wait for it.
// So you write: shsh_launch (case b), the builtins (case a), and
// shsh_execute, which only decides between them.
//
// ----------------------------------------------------------------------
// 1. int shsh_launch(char **args)
// ----------------------------------------------------------------------
// WHY fork first:
//   execvp does not start a program next to yours. It REPLACES the
//   current process with that program. If the shell called execvp
//   directly, the shell itself would become "ls" and be gone when ls
//   ends. So you copy the shell with fork(), and only the copy turns
//   into the program. The original shell waits and then prompts again.
//
// HOW:
//   - Variables: pid_t pid, wpid; int status;
//   - pid = fork();
//     fork returns TWICE, once in each process. The value tells you
//     which process you are in:
//       pid == 0 -> you are the child
//       pid <  0 -> fork failed, there is no child
//       pid >  0 -> you are the parent, pid is the child's id
//   - CHILD (pid == 0):
//       call execvp(args[0], args)
//         args[0] is the program name. The "p" means it searches PATH,
//         so "ls" finds /usr/bin/ls without you typing the full path.
//         args is passed whole: the program receives it as its argv.
//         This is why parseline had to end the list with NULL; that
//         NULL is how execvp knows where the list stops.
//       If execvp returns at all, it failed (command not found, no
//       permission). Report it with perror("shsh"), then
//       exit(EXIT_FAILURE).
//         WHY exit: otherwise the failed child falls back into YOUR
//         shell loop and you get two shells fighting over one terminal.
//         Type a bad command a few times and you would need "exit"
//         several times to leave.
//   - ERROR (pid < 0):
//       perror("shsh"). Nothing to clean up.
//   - PARENT (pid > 0):
//       wait for the child with waitpid(pid, &status, WUNTRACED),
//       inside a do/while that repeats while
//       !WIFEXITED(status) && !WIFSIGNALED(status).
//         WHY wait: without it the next prompt prints in the middle of
//         the program's output, and the finished child stays behind as
//         a zombie in the process table.
//         WHY a loop: with WUNTRACED, waitpid also returns when the
//         child is only paused (Ctrl-Z). WIFEXITED (it ended normally)
//         or WIFSIGNALED (a signal killed it) means really finished.
//         wpid holds waitpid's return value; you can ignore it for now.
//   - return 1;  (1 means "keep the shell running")
//
// ----------------------------------------------------------------------
// 2. Builtins: cd, help, exit
// ----------------------------------------------------------------------
// WHY they can't be normal programs:
//   Each process has its OWN current directory. If cd ran in a forked
//   child, the child would change directory and then die, and the
//   shell would still be where it was. Same with exit: a child exiting
//   doesn't stop the parent's loop. So these run inside the shell
//   process itself, with no fork.
//
// HOW:
//   - Write one function per builtin, all with the SAME shape:
//       int shsh_cd(char **args)
//       int shsh_help(char **args)
//       int shsh_exit(char **args)
//   - shsh_cd:
//       args[1] is the folder ("cd /tmp" -> args[1] is "/tmp").
//       If args[1] == NULL, print an "expected argument to cd" error
//       to stderr. Otherwise call chdir(args[1]); if it returns
//       nonzero it failed, so perror("shsh"). return 1.
//   - shsh_help: print a few lines and the list of builtin names.
//       return 1.
//   - shsh_exit: return 0. That 0 travels back up to shshloop and is
//       what ends the do/while.
//   - Two arrays, kept in the same order:
//       an array of names: "cd", "help", "exit"
//       an array of FUNCTION POINTERS: &shsh_cd, &shsh_help, &shsh_exit
//     Its declaration reads: int (*builtin_func[]) (char **)
//     Read it inside out: builtin_func is an array [], of pointers *,
//     to functions taking (char **), that return int.
//     THIS is a real function pointer, unlike parseline. It lets you
//     call "the function in slot i" without a long if/else chain, and
//     it is why every builtin needs the exact same signature.
//   - int shsh_num_builtins(void): return
//     sizeof(names array) / sizeof(char *). Then adding a builtin later
//     only means adding one entry to each array.
//
// ----------------------------------------------------------------------
// 3. int shsh_execute(char **args)
// ----------------------------------------------------------------------
// Returns 1 = keep looping, 0 = quit.
// HOW:
//   - If args[0] == NULL, the user pressed Enter on an empty line.
//     return 1.  WHY: there is no program name to run or compare.
//   - Loop i from 0 to shsh_num_builtins():
//       if strcmp(args[0], names[i]) == 0, return the result of calling
//       builtin_func[i] with args.
//       Careful: strcmp returns 0 when the strings are EQUAL.
//   - Nothing matched: return shsh_launch(args);
//
// ----------------------------------------------------------------------
// Where things go
// ----------------------------------------------------------------------
//   C must see a function before it is used. Top to bottom:
//   builtin prototypes, the two arrays, shsh_num_builtins, the builtin
//   bodies, shsh_launch, shsh_execute, and then shshloop.
//   In shshloop: start with status = 1, do status = shsh_execute(args),
//   and loop on while (status), not while (!status).
// ======================================================================


void shshloop(void)
{
  char *line;
  int status;
  char *args;

  do
  {
  printf("Shubham's Machine@Mininggggsgsg >");
  line=shsh_read_line();
  //  printf(" %s ",line); // %s is for reading the strring since buffer is strring not just a character 
  args = *shsh_parseline(line);
  // printf("The line is  %s" , args);
  status= *shsh_executethisshit(args);
  } while (!status);
  
}


int main()
{
  shshloop();
  return 0;
}

// Notes 
// How it works:
// - sizeof(char *), not sizeof(char): each slot holds a pointer (8 bytes on your machine), not a character.
// - strtok changes line in place. It writes '\0' over each delimiter and hands back pointers into line. After parsing "ls -l /tmp", the memory looks like this:
// line:   l s \0 - l \0 / t m p \0
//         ^      ^      ^
// tokens: [0]    [1]    [2]    [3]=NULL
//   No words are copied. tokens just points into line.
// - strtok(line, ...) and then strtok(NULL, ...): the first call starts on your string. Passing NULL means "continue where you left off."
// - The size check comes after position++. That way there's always a free slot left for the final NULL.

// Fixes to shshloop

// void shshloop(void)
// {
//   char *line;
//   char **args;
//   int status = 1;

//   do {
//     printf("shsh> ");
//     line = shsh_read_line();
//     args = shsh_parseline(line);
//     for (int i = 0; args[i] != NULL; i++)
//       printf("[%s]\n", args[i]);
//     free(args);
//     free(line);
//   } while (status);
// }

// 1. char *args becomes char **args, to match the new return type.
// 2. Initialize status. Right now it starts as garbage, so while (!status) gives random behavior. Once you write the execute function, have it return 1 for "keep going" and 0 for "exit", and loop on while (status).
// 3. Free both, and free args first. free(args) releases only the array of pointers. The words themselves live inside line, so line must stay alive while you use args.

// I compiled and ran this in a scratch copy with AddressSanitizer:
// - "ls   -l\t/tmp  " became ["ls", "-l", "/tmp"].
// - A 200-word line (which forces the array to grow) parsed with no memory errors.

// I haven't changed your main.c. Say if you want me to put this in.
