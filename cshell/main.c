#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h> 


void shshloop(void){
  int status;
  char *args;
  
  while(!status){
    printf("Shuhbam's Machine@ Local > \t");
    shsh_read_line();
    shsh_parseline(
      *args
    );
    shsh_executeitmkc();
  }
}

char *shsh_parseline(char **args){
    
}


void main(void){
  shshloop();
}



#define LSH_RL_BUFSIZE  1024;
char *shsh_read_line(){
  int bufsize =LSH_RL_BUFSIZE , position=0;
  
  char *buffer = malloc(sizeof(char) * bufsize);

   int c;

  if (!buffer) {
    fprintf(stderr, "lsh: allocation error\n");
    exit(EXIT_FAILURE);
  }

}