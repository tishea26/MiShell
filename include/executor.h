#ifndef EXECUTOR_H
#define EXECUTOR_H

#include "parser.h"

// structure qui permet de gérer une ligne entière de commands

typedef struct {
    char **argv_left;     // Command avant pipe
    char **argv_right;    // Command apres pipe (si elle existe)
    char *infile;         //  <
    char *outfile;        //  >
    int has_pipe;         // 0 ou 1
} exec_plan_t;

exec_plan_t build_exec_plan(command_t *cmd_list);
int exec_simple(char **argv, char *infile, char *outfile);
int exec_pipeline(char **left, char **right, char *infile, char *outfile);
int execute_plan(exec_plan_t *p);
int execute_with_builtins(exec_plan_t *p);
void destroy_exec_plan(exec_plan_t *p);



#endif
