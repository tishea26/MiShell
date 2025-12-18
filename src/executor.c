#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#include <fcntl.h>
#include "parser.h"
#include "executor.h"
#include "funcC.h"
#include "funcB.h"

// helpers for builtin detection/dispatch
static int argv_len(char **argv) {
    int n = 0;
    if (!argv) return 0;
    while (argv[n]) n++;
    return n;
}

static int is_builtin_name(const char *name) {
    return name &&
           (strcmp(name, "myinfo") == 0 ||
            strcmp(name, "myenv") == 0 ||
            strcmp(name, "mymaps") == 0 ||
            strcmp(name, "mydump") == 0||
            strcmp(name, "mylof") == 0 ||
            strcmp(name, "mypstree") == 0 ||
            strcmp(name, "mynetstat") == 0 ||
            strcmp(name, "myarp") == 0 ||
            strcmp(name, "myexe") == 0 ||
            strcmp(name, "myps") == 0);
}

static int is_builtin_argv(char **argv) {
    if (!argv || !argv[0]) return 0;
    return is_builtin_name(argv[0]);
}

static int run_builtin_argv(char **argv) {
    int argc = argv_len(argv);
    if (argc == 0) return 1;

    const char *name = argv[0];

    if (strcmp(name, "mypstree") == 0 ||
        strcmp(name, "mynetstat") == 0 ||
        strcmp(name, "myarp") == 0 ||
        strcmp(name, "myexe") == 0 ||
        strcmp(name, "myps") == 0) {
        if (argc != 1) {
            fprintf(stderr, "Usage: funcB\n");
            return 1;
        }
        return execute_funB(argv);
        }

    if (strcmp(name, "myinfo") == 0) {
        if (argc != 1) {
            fprintf(stderr, "Usage: myinfo\n");
            return 1;
        }
        myinfo();
        return 0;
    }

    if (strcmp(name, "myenv") == 0) {
        if (argc != 2) {
            fprintf(stderr, "Usage: myenv <pid>\n");
            return 1;
        }
        return myenv(argv[1]) ? 0 : 1;
    }

    if (strcmp(name, "mymaps") == 0) {
        if (argc != 2) {
            fprintf(stderr, "Usage: mymaps <pid>\n");
            return 1;
        }
        return mymaps(argv[1]) ? 0 : 1;
    }

    if (strcmp(name, "mydump") == 0) {
        FILE *out = stdout;
        int need_close = 0;

        if (argc == 5) {
            out = fopen(argv[4], "w");
            if (!out) {
                perror("fopen");
                return 1;
            }
            need_close = 1;
        } else if (argc != 4) {
            fprintf(stderr, "Usage: mydump <pid> <start> <end> [outfile]\n");
            return 1;
        }

        int ok = mydump(argv[1], argv[2], argv[3], out);
        if (need_close) fclose(out);
        return ok ? 0 : 1;
    }

    if (strcmp(name, "mylof") == 0){
        if (argc != 2) {
            fprintf(stderr, "Usage: mylof <pid>\n");
            return 1;
        }
        return mylof(argv[1]) ? 0 : 1;
    }

    return 1;
}

exec_plan_t build_exec_plan(command_t *cmd_list) {
    exec_plan_t plan = {0};

    command_t *cur = cmd_list;
    int reading_right_side = 0;

    while (cur) {
        switch (cur->type) {

            // la commande a gauche simple
            case CMD_SIMPLE:
                if (!reading_right_side && plan.argv_left == NULL) {
                    plan.argv_left = cur->argv;
                } else if (reading_right_side && plan.argv_right == NULL) {
                    plan.argv_right = cur->argv;
                }
                break;

            // pipe (une seule pipe)
            case CMD_TOPIPE:
                if (plan.argv_left == NULL) {
                    plan.argv_left = cur->argv; // si la tête est de type TOPIPE, récupérer argv côté gauche
                }
                plan.has_pipe = 1;
                reading_right_side = 1;
                break;

            // redirection input: < f1
            case CMD_TOREDIR_IN:
                if (cur->next && cur->next->argv)
                    plan.infile = cur->next->argv[0];
                if (!reading_right_side && plan.argv_left == NULL) {
                    plan.argv_left = cur->argv;
                } else if (reading_right_side && plan.argv_right == NULL) {
                    plan.argv_right = cur->argv;
                }
                break;

            // redirection output: > f2
            case CMD_TOREDIR_OUT:
                if (cur->next && cur->next->argv)
                    plan.outfile = cur->next->argv[0];
                if (!reading_right_side && plan.argv_left == NULL) {
                    plan.argv_left = cur->argv;
                } else if (reading_right_side && plan.argv_right == NULL) {
                    plan.argv_right = cur->argv;
                }
                break;

            default:
                break;
        }

        cur = cur->next;
    }

    return plan;
}

// execution d'une commande sans pipe avec 0 à 2 redirections
int exec_simple(char **argv, char *infile, char *outfile) {
    if (!argv || !argv[0]) {
        errno = EINVAL;
        return -1;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return -1;
    }

    if (pid == 0) {
        // enfant

        if (infile) {
            int fd = open(infile, O_RDONLY);
            if (fd < 0) { perror("open infile"); exit(1); }
            dup2(fd, STDIN_FILENO);
            close(fd);
        }

        if (outfile) {
            int fd = open(outfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd < 0) { perror("open outfile"); exit(1); }
            dup2(fd, STDOUT_FILENO);
            close(fd);
        }
        execvp(argv[0], argv);
        perror("execvp");
        exit(1);
    }

    int status;
    if (waitpid(pid, &status, 0) < 0) {
        perror("waitpid");
        return -1;
    }
    if (WIFEXITED(status)) return WEXITSTATUS(status);
    return -1;
}

// execution des commands de la forme: cmd1 [ < infile ]? | cmd2 [ > outfile ]?

int exec_pipeline(char **left, char **right, char *infile, char *outfile) {
    if (!left || !left[0] || !right || !right[0]) {
        errno = EINVAL;
        return -1;
    }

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
    if (pidA == 0) {
        // fils gauche
        dup2(fd[1], STDOUT_FILENO);
        close(fd[0]);
        close(fd[1]);

        if (infile) {
            int f = open(infile, O_RDONLY);
            if (f < 0) { perror("infile"); exit(1); }
            dup2(f, STDIN_FILENO);
            close(f);
        }

        execvp(left[0], left);
        perror("execvp A");
        exit(1);
    }

    pid_t pidB = fork();
    if (pidB < 0) {
        perror("fork");
        close(fd[0]);
        close(fd[1]);
        waitpid(pidA, NULL, 0);
        return -1;
    }
    if (pidB == 0) {
        // fils droit
        dup2(fd[0], STDIN_FILENO);
        close(fd[0]);
        close(fd[1]);

        if (outfile) {
            int f = open(outfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (f < 0) { perror("outfile"); exit(1); }
            dup2(f, STDOUT_FILENO);
            close(f);
        }

        execvp(right[0], right);
        perror("execvp B");
        exit(1);
    }

    close(fd[0]);
    close(fd[1]);

    int statusA = 0, statusB = 0;
    if (waitpid(pidA, &statusA, 0) < 0) perror("waitpid A");
    if (waitpid(pidB, &statusB, 0) < 0) perror("waitpid B");
    if (WIFEXITED(statusB)) return WEXITSTATUS(statusB);
    return -1;
}


int execute_plan(exec_plan_t *p) {
    if (!p) {
        errno = EINVAL;
        return -1;
    }

    if (p->has_pipe) {
        return exec_pipeline(p->argv_left, p->argv_right, p->infile, p->outfile);
    } else {
        return exec_simple(p->argv_left, p->infile, p->outfile);
    }
}



// fonctions helper pour les commandes built_in avec plan d'exec
static int exec_builtin_simple(char **argv, char *infile, char *outfile) {
    if (!argv || !argv[0]) {
        errno = EINVAL;
        return -1;
    }

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        return -1;
    }

    if (pid == 0) {
        if (infile) {
            int fd = open(infile, O_RDONLY);
            if (fd < 0) { perror("open infile"); _exit(1); }
            dup2(fd, STDIN_FILENO);
            close(fd);
        }

        if (outfile) {
            int fd = open(outfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (fd < 0) { perror("open outfile"); _exit(1); }
            dup2(fd, STDOUT_FILENO);
            close(fd);
        }

        int rc = run_builtin_argv(argv);
        _exit(rc);
    }

    int status = 0;
    if (waitpid(pid, &status, 0) < 0) {
        perror("waitpid");
        return -1;
    }
    if (WIFEXITED(status)) return WEXITSTATUS(status);
    return -1;
}

static int exec_pipeline_with_builtins(exec_plan_t *p, int left_builtin, int right_builtin) {
    if (!p || !p->argv_left || !p->argv_right) {
        errno = EINVAL;
        return -1;
    }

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
    if (pidA == 0) {
        dup2(fd[1], STDOUT_FILENO);
        close(fd[0]);
        close(fd[1]);

        if (p->infile) {
            int f = open(p->infile, O_RDONLY);
            if (f < 0) { perror("infile"); _exit(1); }
            dup2(f, STDIN_FILENO);
            close(f);
        }

        if (left_builtin) {
            int rc = run_builtin_argv(p->argv_left);
            _exit(rc);
        }

        execvp(p->argv_left[0], p->argv_left);
        perror("execvp left");
        _exit(1);
    }

    pid_t pidB = fork();
    if (pidB < 0) {
        perror("fork");
        close(fd[0]);
        close(fd[1]);
        waitpid(pidA, NULL, 0);
        return -1;
    }
    if (pidB == 0) {
        dup2(fd[0], STDIN_FILENO);
        close(fd[0]);
        close(fd[1]);

        if (p->outfile) {
            int f = open(p->outfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (f < 0) { perror("outfile"); _exit(1); }
            dup2(f, STDOUT_FILENO);
            close(f);
        }

        if (right_builtin) {
            int rc = run_builtin_argv(p->argv_right);
            _exit(rc);
        }

        execvp(p->argv_right[0], p->argv_right);
        perror("execvp right");
        _exit(1);
    }

    close(fd[0]);
    close(fd[1]);

    int statusA = 0, statusB = 0;
    if (waitpid(pidA, &statusA, 0) < 0) perror("waitpid left");
    if (waitpid(pidB, &statusB, 0) < 0) perror("waitpid right");
    if (WIFEXITED(statusB)) return WEXITSTATUS(statusB);
    return -1;
}

int execute_with_builtins(exec_plan_t *plan) {
    if (!plan) {
        errno = EINVAL;
        return -1;
    }

    int left_builtin = is_builtin_argv(plan->argv_left);
    int right_builtin = is_builtin_argv(plan->argv_right);

    if (plan->has_pipe && (left_builtin || right_builtin)) {
        return exec_pipeline_with_builtins(plan, left_builtin, right_builtin);
    }

    if (left_builtin) {
        return exec_builtin_simple(plan->argv_left, plan->infile, plan->outfile);
    }

    return execute_plan(plan);
}


void destroy_exec_plan(exec_plan_t *p) {
    if (!p) return;
    p->argv_left = NULL;
    p->argv_right = NULL;
    p->infile = NULL;
    p->outfile = NULL;
    p->has_pipe = 0;
}
