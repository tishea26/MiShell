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

command_t *parse_line(tok_chain *chain) {
    tok_chain *p_tok_ch = chain;
    int pipe_count = 0;
    int redirect_count = 0;

    switch (p_tok_ch->type) {
        case ARG:
            // Gestion rapide - Si l'utilisateur tape "fin", on renvoie CMD_EXIT
            if (strcmp(p_tok_ch->value, "fin") == 0) {
                return create_cmd(CMD_EXIT);
            }
            return create_cmd(CMD_SIMPLE); // BEURK
            break;

        case PIPE:
            pipe_count++;
            break;

        case REDIRECT_IN:
            redirect_count++;
            break;

        case REDIRECT_OUT:
            redirect_count++;
            break;
        
        default:
            break;
    }

    // Vérification d'erreurs
    // Limites
    if (pipe_count > MAX_PIPE || redirect_count > MAX_REDIRECT) { // Je pourrais améliorer ces conditions pour avoir des erreurs plus détaillées.
        return create_cmd(CMD_ERROR);
    }

    // Erreur de syntaxes

    // Cas temporaire de fin
    return create_cmd(CMD_ERROR);
}

void free_command(command_t *cmd) {
    free(cmd);
}