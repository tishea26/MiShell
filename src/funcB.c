#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#include "funcB.h"

int run_pipeline(int n_cmds, char ***cmds) {

    if (n_cmds == 1) {
        pid_t pid = fork();
        if (pid == 0) {
            execvp(cmds[0][0], cmds[0]);
            perror("execvp"); //si l'exec échoue
            _exit(127);
        } else { 
            int status;
            if (waitpid(pid, &status, 0) < 0) {
                perror("waitpid");
                return -1;
            }
            return WIFEXITED(status) ? WEXITSTATUS(status) : -1;
        }
    }
    if (n_cmds == 2) {
        int fd[2];
        pipe(fd);
        pid_t pidA = fork();
        if (pidA == 0) { /* enfant A : écrit dans la pipe -> stdout */
            close(fd[0]);
            dup2(fd[1], STDOUT_FILENO);
            close(fd[1]);
            execvp(cmds[0][0], cmds[0]);
            perror("execvp");
            _exit(127);
        }
        pid_t pidB = fork();
        if (pidB < 0) {
            perror("fork");
            /* tenter de nettoyer et attendre A pour éviter zombie */
            close(fd[0]); 
            close(fd[1]);
            waitpid(pidA, NULL, 0);
            return -1;
        }
        if (pidB == 0) { /* enfant B : lit depuis la pipe -> stdin */
            close(fd[0]);
            dup2(fd[0], STDIN_FILENO);
            close(fd[1]);
            execvp(cmds[1][0], cmds[1]);
            perror("execvp");
            _exit(127);
        }

        /* parent : ferme les fd de la pipe et attend les deux enfants */
        close(fd[0]);
        close(fd[1]);
        int statusA = 0, statusB = 0;
        if (waitpid(pidA, &statusA, 0) < 0) {
            perror("waitpid pidA");
        }
        if (waitpid(pidB, &statusB, 0) < 0) {
            perror("waitpid pidB");
        }
        if (WIFEXITED(statusB)) return WEXITSTATUS(statusB);
        return -1;
    }
}
