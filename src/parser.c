#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.h"

// Il ne faut pas oublier le fait que je doive intégrer les pipes et redirections
// Commençons d'abord par une commande simple.

// C'est lors de l'ajout d'une commande qu'on va faire la transformation en argv.
command_t *create_cmd(command_type_t type, int argc, tok_chain *chain) {
    command_t *cmd = malloc(sizeof(command_t));

    cmd->type = type;
    cmd->argc = argc;

    // NE PAS OUBLIER DE DOUBLER LE PREMIER ARGUMENT, ça change argc ATTENTION ATTENTION /!\

    cmd->argv = malloc(sizeof(char*) * (argc+1));
    for (int i = 0; i < argc; i++) {
        // On fait la copie des éléments de la chaîne de tokens
        cmd->argv[i] = malloc(sizeof(char) * (strlen(chain->value)+1));
        strcpy(cmd->argv[i], chain->value);

        chain = chain->next;
    }
    // On aura toujours argv[argc] = NULL
    cmd->argv[argc] = NULL;

    cmd->next = NULL;

    return cmd;
}

command_t *append_cmd(command_t *cmd, command_type_t type, int argc, tok_chain *chain) {
    if (cmd == NULL) {
        return create_cmd(type, argc, chain);
    } else {
        return NULL;
    }
}

command_t *parse_line(tok_chain *chain) {
    command_t *cmd = NULL;

    tok_chain *curr_tok_ch = chain;
    tok_chain *start = chain;

    int argc = 0;

    int pipe_count = 0;
    int redirect_count = 0;

    while (curr_tok_ch != NULL) {
        if (curr_tok_ch->type == ARG) {
            // Nouvel argument
            argc++;

            // Gestion rapide - Si l'utilisateur tape "fin", on renvoie CMD_EXIT
            if (strcmp(curr_tok_ch->value, "fin") == 0) {
                return create_cmd(CMD_EXIT, 0, NULL);
            }
        } else {
            // Caractère spécial
            switch (curr_tok_ch->type) {
                case PIPE:              // La commande lue précédemment sera TOPIPE
                    pipe_count++;
                    cmd = append_cmd(cmd, CMD_TOPIPE, argc, start);
                    break;

                case REDIRECT_IN:       // La commande lue précédemment sera TOREDIR_IN
                    redirect_count++;
                    cmd = append_cmd(cmd, CMD_TOREDIR_IN, argc, start);
                    break;

                case REDIRECT_OUT:      // La commande lue précédemment sera TOREDIR_OUT
                    redirect_count++;
                    cmd = append_cmd(cmd, CMD_TOREDIR_OUT, argc, start);
                    break;
                
                default:
                    break;
            }

            // On réinitialise ici
            start = curr_tok_ch->next;
        }

        // Vérification d'erreurs
        // Limites
        if (pipe_count > MAX_PIPE || redirect_count > MAX_REDIRECT) { // Je pourrais améliorer ces conditions pour avoir des erreurs plus détaillées.
            return create_cmd(CMD_ERROR, -1, NULL);
        }

        // Erreur de syntaxes
        
        // On continue
        curr_tok_ch = curr_tok_ch->next;
    }

    // On free les tokens
    free_tok_chain(chain);

    return cmd;
}

void free_command(command_t *cmd) {
    free(cmd);
}