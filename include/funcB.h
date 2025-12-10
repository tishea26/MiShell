#ifndef FUNCB_H
#define FUNCB_H

#include "parser.h"

int setup_redirections(const char *infile, const char *outfile);
int apply_redirections_from_command(command_t *cmd);
int run_simple(command_t *cmd);
int run_pipeline(command_t *cmd);
int run_command_list(command_t *cmd);  // Executor pour les commandes externes

#endif








