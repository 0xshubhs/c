#include <stdio.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h> 

int LSH_RL_BUFSIZE = 1024;

void shshloop(void){
  
}


void main(){
    shshloop();
}



char *lsh_read_line(){
  int bufsize = LSH_RL_BUFSIZE, position=0;
  
  char *buffer = malloc(sizeof(char) * bufsize);

   int c;

  if (!buffer) {
    fprintf(stderr, "lsh: allocation error\n");
    exit(EXIT_FAILURE);
  }

}