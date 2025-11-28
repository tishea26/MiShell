#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.h"

// Il ne faut pas oublier le fait que je doive intégrer les pipes et redirections
// Commençons d'abord par une commande simple.

command_t *create_cmd(command_type_t type) {
    command_t *cmd = malloc(sizeof(command_t));

    cmd->type = type;

    return cmd;
}

command_t *parse_line(const char *line) {
    // Gestion rapide - Si l'utilisateur tape "fin", on renvoie CMD_EXIT
    if (strcmp(line, "fin") == 0) {
        return create_cmd(CMD_EXIT);
    }

    // Réel parsing :
    

    // Sinon, commande simple
    return create_cmd(CMD_SIMPLE);
}

void free_command(command_t *cmd) {
    free(cmd);
}