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

    if (argc > 0) { // S'il n'y a pas d'argument alors pas de malloc.
        argc++; // Le doublon fait augmenter le compte
        cmd->argc = argc;

        cmd->argv = malloc(sizeof(char*) * (argc+1));

        // On double le premier argument
        cmd->argv[0] = malloc(sizeof(char) * (strlen(chain->value)+1));
        strcpy(cmd->argv[0], chain->value);
    } else {
        cmd->argc = 0;
        cmd->argv = NULL;
    }
    
    // On fait la copie des éléments de la chaîne de tokens
    for (int i = 0; i < argc-1; i++) {
        cmd->argv[i+1] = malloc(sizeof(char) * (strlen(chain->value)+1));
        strcpy(cmd->argv[i+1], chain->value);

        chain = chain->next;
    }

    // On aura toujours argv[argc] = NULL sauf si pas d'arguments
    if (cmd->argv != NULL) cmd->argv[argc] = NULL;

    cmd->next = NULL;

    return cmd;
}

command_t *append_cmd(command_t *cmd, command_type_t type, int argc, tok_chain *chain) {
    if (cmd == NULL) {
        return create_cmd(type, argc, chain);
    } else {
        // On recherche la fin de la commande
        command_t *cmd_save = cmd;
        while (cmd_save->next != NULL) {
            cmd_save = cmd_save->next;
        }

        command_t *new_cmd = create_cmd(type, argc, chain);
        cmd_save->next = new_cmd;
        return cmd;
    }
}

void free_command(command_t *cmd) {
    if (cmd != NULL) {
        // On free les arguments de la chaîne d'arguments argv
        if (cmd->argc > 0) {
            for (int i = 0; i < cmd->argc+1; i++) {
                free(cmd->argv[i]);
            }
        }
        if (cmd->argv != NULL) free(cmd->argv); // On free le tableau
        free_command(cmd->next);
        free(cmd);
    }
}

void print_cmd(command_t *cmd) {
    if (cmd != NULL) {
        if (cmd->next != NULL) { // Pas la fin
            printf("cmd: type=%d, argc=%d\n", cmd->type, cmd->argc);
        } else {
            printf("cmd: type=%d, argc=%d\n", cmd->type, cmd->argc);
        }

        for (int i = 0; i < cmd->argc; i++) {
            printf("argv[%d] = %s\n", i, cmd->argv[i]);
        }
        print_cmd(cmd->next);
    }
}

command_t *parser(tok_chain *chain) {
    command_t *cmd = NULL;

    tok_chain *curr_tok_ch = chain;
    tok_chain *start = chain;

    int argc = 0;

    int pipe_count = 0;
    int redirect_count = 0;

    while (curr_tok_ch != NULL) {
        printf("argc = %d | type = %d\n", argc, curr_tok_ch->type);
        if (curr_tok_ch->type == ARG) {
            // Nouvel argument
            argc++;

            // Gestion rapide - Si l'utilisateur tape "fin", on renvoie CMD_EXIT
            if (strcmp(curr_tok_ch->value, "fin") == 0) {
                free_command(cmd); // Il faut free si on a déjà commencé à la générer.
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
            argc = 0;
        }

        // Vérification d'erreurs
        // Limites
        if (pipe_count > MAX_PIPE || redirect_count > MAX_REDIRECT) { // Je pourrais améliorer ces conditions pour avoir des erreurs plus détaillées.
            free_command(cmd);  // Il faut free si on a déjà commencé à la générer.
            return create_cmd(CMD_ERROR, -1, NULL);
        }

        // Erreur de syntaxes
        
        // On continue
        curr_tok_ch = curr_tok_ch->next;
    }

    // Il faut mettre la dernière commande simple
    cmd = append_cmd(cmd, CMD_SIMPLE, argc, start);

    return cmd;
}
