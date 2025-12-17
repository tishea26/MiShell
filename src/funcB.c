#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#include <fcntl.h>
#include "parser.h"


int setup_redirections(const char *infile, const char *outfile) {
    int fd;
    if (infile) {
        fd = open(infile, O_RDONLY);
        if (fd < 0) {
            perror("open infile");
            return -1;
        }
        if (dup2(fd, STDIN_FILENO) < 0) {
            perror("dup2 infile");
            close(fd);
            return -1;
        }
        close(fd);
    }

    if (outfile) {
        int flags = O_WRONLY | O_CREAT | O_TRUNC;
        fd = open(outfile, flags, 0644);
        if (fd < 0) {
            perror("open outfile");
            return -1;
        }
        if (dup2(fd, STDOUT_FILENO) < 0) {
            perror("dup2 outfile");
            close(fd);
            return -1;
        }
        close(fd);
    }
    return 0;
}

int apply_redirections_from_command(command_t *cmd) {
    const char *infile = NULL;
    const char *outfile = NULL;

    if (cmd->type == CMD_TOREDIR_IN) {
        if (!cmd->next || !cmd->next->argv || !cmd->next->argv[0]) {
            errno = EINVAL;
            return -1;
        }
        infile = cmd->next->argv[0];
    } else if (cmd->type == CMD_TOREDIR_OUT) {
        if (!cmd->next || !cmd->next->argv || !cmd->next->argv[0]) {
            errno = EINVAL;
            return -1;
        }
        outfile = cmd->next->argv[0];
    }
    return setup_redirections(infile, outfile);
}

int run_simple(command_t *cmd) { //cas : une seule commande A
    pid_t pid = fork();
        if (pid < 0) {
        perror("fork");
         return -1;
    }
    if (pid == 0) { // enfant 
        if (cmd->type == CMD_TOREDIR_IN || cmd->type == CMD_TOREDIR_OUT) {
            if (apply_redirections_from_command(cmd) < 0) {
                perror("redirection");
                _exit(127);
            }
        }
        execvp(cmd -> argv[0], cmd -> argv);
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

int run_pipeline(command_t *cmd) { // cas : exactement 2 commandes (A | B) 
    int fd[2];
    if (pipe(fd) < 0) {
        perror("pipe");
        return -1;
    }
    pid_t pidA = fork();
    if (pidA < 0) {
        perror("fork");
        close(fd[0]); 
        close(fd[1]);
        return -1;
    }

    if (pidA == 0) { // enfant A (writer) 
        if (dup2(fd[1], STDOUT_FILENO) < 0) { perror("dup2"); _exit(127); }
        // Ne pas écraser la pipe si l'utilisateur a > 
        if (cmd->type == CMD_TOREDIR_IN || cmd->type == CMD_TOREDIR_OUT) {
            if (apply_redirections_from_command(cmd) < 0) { 
                perror("redirection A"); 
                _exit(127); 
            }
        }
        close(fd[0]); 
        close(fd[1]);
        execvp(cmd->argv[0], cmd->argv);
        perror("execvp A");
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
        if (dup2(fd[0], STDIN_FILENO) < 0) {
            perror("dup2");
            _exit(127);
        }
        /* redirs pour B */
        if (cmd->next->type == CMD_TOREDIR_IN || cmd->next->type == CMD_TOREDIR_OUT) {
            if (apply_redirections_from_command(cmd->next) < 0) { 
                perror("redirection B"); 
                _exit(127); 
            }
        }

        close(fd[0]); 
        close(fd[1]);
        execvp(cmd->next->argv[0], cmd->next->argv);
        perror("execvp B");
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
    return WIFEXITED(statusB) ? WEXITSTATUS(statusB) : -1;
}

// dispatcher : appelle la bonne fonction selon la tête de liste command_t
int run_command_list(command_t *cmd) {
    if (!cmd) { 
        errno = EINVAL; 
        return -1; 
    }

    switch (cmd->type) {
        case CMD_SIMPLE:
            return run_simple(cmd);
        case CMD_TOPIPE:
            return run_pipeline(cmd);
        case CMD_TOREDIR_IN:
        case CMD_TOREDIR_OUT:
            // redirection attachée : exécuter la commande (child) avec redirection 
            return run_simple(cmd);
        default:
            errno = EINVAL;
            return -1;
    }
}

int execute_funB(command_t *cmd) {
    if (!cmd || !cmd->argv || !cmd->argv[0]) {
        errno = EINVAL;
        return -1;
    }

    /* mypstree */
    if (strcmp(cmd->argv[0], "mypstree") == 0) {
        static char *argv[] = { "pstree", "-p", NULL };
        cmd->argv = argv;
        return run_command_list(cmd);
    }

    /* mynetstat */
    if (strcmp(cmd->argv[0], "mynetstat") == 0) {
        static char *argv[] = { "netstat", "-tunap", NULL };
        cmd->argv = argv;
        return run_command_list(cmd);
    }

    /* myarp */
    if (strcmp(cmd->argv[0], "myarp") == 0) {
        static char *argv[] = { "arp", "-n", NULL };
        cmd->argv = argv;
        return run_command_list(cmd);
    }

    /* myexe */
    if (strcmp(cmd->argv[0], "myexe") == 0) {
        static char *argv[] = {"sh","-c",
            "find /usr/bin -type f -executable -print0 | xargs -0 file -b | grep ELF",
            NULL};
        cmd->argv = argv;
        return run_command_list(cmd);
    }

    /* myps = ps | awk */
    if (strcmp(cmd->argv[0], "myps") == 0) {
        command_t *awk_cmd = malloc(sizeof(command_t));
        command_t *ps_cmd  = malloc(sizeof(command_t));
        if (!awk_cmd || !ps_cmd) {
            perror("malloc");
            free(awk_cmd);
            free(ps_cmd);
            return -1;
        }

        static char *ps_argv[] = {"ps","-eo",
            "pid,ppid,uid,vsz,rss,cmd",
            "--no-headers",
            NULL};

        static char *awk_argv[] = {"awk",
            "{ v += $4; r += $5; print $0 } END { printf(\"SUM VSZ=%d RSS=%d\\n\", v, r) }",
            NULL};

        ps_cmd->type = CMD_TOPIPE;
        ps_cmd->argv = ps_argv;
        ps_cmd->next = awk_cmd;

        awk_cmd->type = cmd -> type;
        awk_cmd->argv = awk_argv;
        awk_cmd->next = cmd -> next;

        return run_command_list(ps_cmd);
    }

    /* not a B function */
    return -1;
}
