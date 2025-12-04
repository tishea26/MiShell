
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#include <fcntl.h>

int run_simple(char **cmds) { //cas : une seule commande A
    pid_t pid = fork();
        if (pid < 0) {
        perror("fork");
         return -1;
    }
    if (pid == 0) { // enfant 
        execvp(cmds[0], cmds);
        // si execvp échoue
        perror("execvp");
        _exit(127);
    } else { // parent 
        int status;
        if (waitpid(pid, &status, 0) < 0) {
            perror("waitpid");
            return -1;
        }
        return WIFEXITED(status) ? WEXITSTATUS(status) : -1;
    }
}

int run_pipeline(char ***cmds) { // cas : exactement 2 commandes (A | B) 
    int fd[2];
    if (pipe(fd) < 0) {
        perror("pipe");
        return -1;
    }
    pid_t pidA = fork();
    if (pidA < 0) {
        perror("fork");
        close(fd[0]); close(fd[1]);
        return -1;
    }
    if (pidA == 0) { // enfant A : écrit dans la pipe -> stdout 
        close(fd[0]);
        if (dup2(fd[1], STDOUT_FILENO) < 0) {
            perror("dup2");
            _exit(127);
        }
        close(fd[1]);
        execvp(cmds[0][0], cmds[0]);
        perror("execvp");
        _exit(127);
    }
    // parent continue : fork pour B 
    pid_t pidB = fork();
    if (pidB < 0) {
        perror("fork");
        // tenter de nettoyer et attendre A pour éviter zombie 
        close(fd[0]); 
        close(fd[1]);
        waitpid(pidA, NULL, 0);
        return -1;
    }
    if (pidB == 0) { // enfant B : lit depuis la pipe -> stdin 
        close(fd[1]);
        if (dup2(fd[0], STDIN_FILENO) < 0) {
            perror("dup2");
            _exit(127);
        }
        close(fd[0]);
        execvp(cmds[1][0], cmds[1]);
        perror("execvp");
        _exit(127);
    }
    // parent : ferme les fd de la pipe et attend les deux enfants 
    close(fd[0]);
    close(fd[1]);
    int statusA = 0, statusB = 0;
    if (waitpid(pidA, &statusA, 0) < 0) {
        perror("waitpid pidA");
    }
    if (waitpid(pidB, &statusB, 0) < 0) {
        perror("waitpid pidB");
    }
    // retourner le code de sortie du dernier processus (B) si possible 
    if (WIFEXITED(statusB)) return WEXITSTATUS(statusB);
    return -1;
}


