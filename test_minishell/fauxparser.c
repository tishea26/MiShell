#include <string.h>
#include <stdlib.h>
#include "fauxparser.h"

command_t* parse_line(const char *line) {
    // Cas test : si l'utilisateur tape "fin", on renvoie CMD_EXIT
    if (strcmp(line, "fin") == 0) {
        command_t *cmd = malloc(sizeof(command_t));
        cmd->type = CMD_EXIT;
        return cmd;
    }

    // Sinon → commande simple factice
    command_t *cmd = malloc(sizeof(command_t));
    cmd->type = CMD_SIMPLE;
    return cmd;
}

void free_command(command_t *cmd) {
    free(cmd);
}
