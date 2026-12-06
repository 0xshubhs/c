#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

#define LSH_RL_BUFSIZE 1024;
char *shsh_read_line(){
  char input=getchar();
  printf("%c\n",input);
  return &input;
  // return EXIT_FAILURE;
}

#define LSH_TOK_BUFSIZE 64
#define LSH_TOK_DELIM " \t\r\n\a"
char *shsh_parseline(char args)
{
  return 0;
}

void shshloop(void)
{
  char line;
  int status;
  char *args;
  printf("Shubham's Machine@Mininggggsgsg >");

  do
  {
   printf("> ");
   line=*shsh_read_line();
   args = shsh_parseline(line);
  //  status=shsh_executethisshit(args);
  } while (!status);
  
}


int main()
{
  shshloop();
  return 0;
}