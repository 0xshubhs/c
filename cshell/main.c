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

#define LSH_TOK_BUFSIZE 64
#define LSH_TOK_DELIM " \t\r\n\a"
char *shsh_parseline(char **args)
{ // check if the upcoming commands are in builtin_fns,
  if(args ){

  }

  return 0;
}

void shshloop(void)
{
  char *line;
  int status;
  char *args;

  do
  {
   printf("Shubham's Machine@Mininggggsgsg >");
   line=shsh_read_line();
   printf(" %s ",line); // %s is for reading the strring since buffer is strring not just a character 
  //  args = shsh_parseline(line);
  //  status=shsh_executethisshit(args);
  } while (!status);
  
}


int main()
{
  shshloop();
  return 0;
}