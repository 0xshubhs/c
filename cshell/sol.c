#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

/*
  Function Declarations for builtin shell commands:
 */
int shsh_cd(char **args);
int shsh_help(char **args);
int shsh_exit(char **args);
int shsh_touch(char**args);

char *builtin_str[] = {
  "cd",
  "help",
  "exit",
  "touch"
};
// kinda how we define types in ts and in golang 
// lgtm
int (*builtin_func[]) (char **) = {
  &shsh_cd,
  &shsh_help,
  &shsh_exit,
  &shsh_touch
};

int lsh_num_builtins() {
  return sizeof(builtin_str) / sizeof(char *);
}

int shsh_touch(char **args){
  printf("printing args",args);
  return 0;
}

int shsh_cd(char **args)
{
  if (args[1] == NULL) {
    fprintf(stderr, "lsh: expected argument to \"cd\"\n");
  } else {
    if (chdir(args[1]) != 0) {
      perror("lsh");
    }
  }
  return 1;
}


int shsh_help(char **args)
{
  int i;
  printf("Shubham's LSH\n");
  printf("Type program names and arguments, and hit enter.\n");
  printf("The following are built in:\n");

  for (i = 0; i < lsh_num_builtins(); i++) {
    printf("  %s\n", builtin_str[i]);
  }

  printf("Use the man command for information on other programs.\n");
  return 1;
}


int shsh_exit(char **args)
{
  return 0;
}


int lsh_launch(char **args)
{
  pid_t pid, wpid;
  int status;

  pid = fork();
  if (pid == 0) {
    // Child process
    if (execvp(args[0], args) == -1) {
      perror("lsh");
    }
    exit(EXIT_FAILURE);
  } else if (pid < 0) {
    // Error forking
    perror("lsh");
  } else {
    // Parent process
    do {
      wpid = waitpid(pid, &status, WUNTRACED);
    } while (!WIFEXITED(status) && !WIFSIGNALED(status));
  }
  return 1;
}


int lsh_execute(char **args)
{
  int i;

  // if (args[0] == NULL) {
  //   // An empty command was entered.
  //   return 1;
  // }

  for (i = 0; i < lsh_num_builtins(); i++) {
    if (strcmp(args[0], builtin_str[i]) == 0) {
      return (*builtin_func[i])(args);
    }
  }

  return lsh_launch(args);
}

/**
 @brief Read a line of input from stdin.
 @return The line from stdin.
 */
#define LSH_RL_BUFSIZE 1024
char *lsh_read_line(void){
  int bufsize=LSH_RL_BUFSIZE;
  int position = 0;
  char *buffer = malloc(sizeof(char) * LSH_RL_BUFSIZE);
  int c;
  
  if (!buffer) {
    fprintf(stderr, "lsh: allocation error\n");
    exit(EXIT_FAILURE);
  }
  
  while (1) {
    // Read a character
    c = getchar();
    
    // If we hit EOF, replace it with a null character and return.
    if (c == EOF || c == '\n') {
      buffer[position] = '\0';
      return buffer;
    } else {
      buffer[position] = c;
    }
    position++;
    
    // If we have exceeded the buffer, reallocate.
    if (position >= LSH_RL_BUFSIZE) {
      bufsize += LSH_RL_BUFSIZE;
      buffer = realloc(buffer, bufsize);
      if (!buffer) {
        fprintf(stderr, "lsh: allocation error\n");
        exit(EXIT_FAILURE);
      }
    }
  }
}

#define LSH_TOK_BUFSIZE 64
#define LSH_TOK_DELIM " \t\r\n\a"
/**
   @brief Split a line into tokens (very naively).
   @param line The line.
   @return Null-terminated array of tokens.
 */
char **lsh_split_line(char *line)
{
  int bufsize = LSH_TOK_BUFSIZE, position = 0;
  char **tokens = malloc(bufsize * sizeof(char*));
  char *token;

  if (!tokens) {
    fprintf(stderr, "lsh: allocation error\n");
    exit(EXIT_FAILURE);
  }

  token = strtok(line, LSH_TOK_DELIM);
  while (token != NULL) {
    tokens[position] = token;
    position++;

    if (position >= bufsize) {
      bufsize += LSH_TOK_BUFSIZE;
      tokens = realloc(tokens, bufsize * sizeof(char*));
      if (!tokens) {
        fprintf(stderr, "lsh: allocation error\n");
        exit(EXIT_FAILURE);
      }
    }

    token = strtok(NULL, LSH_TOK_DELIM);
  }
  tokens[position] = NULL;
  return tokens;
}

/**
   @brief Loop getting input and executing it.
 */
void lsh_loop(void)
{
  char *line;
  char **args;
  int status;

  while(status){
  printf("shubham's-Mac@Mine-Laptop > ");   
    line = lsh_read_line();
    args = lsh_split_line(line);
    status = lsh_execute(args);

    free(line);
    free(args);
  }

  // do {
  //   printf("shubham's-Mac@Mine-Laptop > ");   
  //   line = lsh_read_line();
  //   args = lsh_split_line(line);
  //   status = lsh_execute(args);

  //   free(line);
  //   free(args);
  // } while (status);
}

/**
   @brief Main entry point.
   @param argc Argument count.
   @param argv Argument vector.
   @return status code
 */
int main(int argc, char **argv)
{
  // Load config files, if any.
  // Run command loop.
  lsh_loop();

  // Perform any shutdown/cleanup.

  return EXIT_SUCCESS;
}
