#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h> 
#include <sys/types.h>
#include <sys/wait.h>
#include "funcB.h"


int main(int argc, char ***cmd_argv) { 
    if (argc == 1) { 
        int n = fork(); 
        if (n == 0) { 
            execvp(cmd_argv[0][0], cmd_argv[0]); 
        } else { 
            waitpid(n); exit(0); 
        } 
    } 
    int fd[2]; 
    pipe(fd); 
    if (fork()) { 
        close(fd[0]); 
        dup2(fd[1],1); 
        close(fd[1]); 
        execvp(cmd_argv[0][0], cmd_argv[0]); 
    } else { 
        close(fd[1]);
        dup2(fd[0],0); 
        close(fd[0]); 
        execvp(cmd_argv[1][0], cmd_argv[1]); 
    } 
    return 0; 
}