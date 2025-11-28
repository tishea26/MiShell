#ifndef PARSER_H
#define PARSER_H
#include "lexer.h"

typedef enum {
    CMD_SIMPLE,         // Cette commande n'est pas suivie d'un caractère spécial
    CMD_TOPIPE,         // Cette commande est suivie d'un pipe '|'
    CMD_TOREDIR_IN,     // Cette commande est suivie d'une redirection_in '<'
    CMD_TOREDIR_OUT,    // Cette commande est suivie d'une redirection_out '>'
    CMD_EXIT,           // Commande de sortie du terminal Mishell
    CMD_ERROR           // Equivalent au CMD_EXIT sauf qu'il est provoqué par une erreur -> Possibilité de faire de la gestion
} command_type_t;

typedef struct _command_t {
    command_type_t type;
    int argc;
    char **argv;
    struct _command_t *next;  
} command_t;

/**
 * @brief Elle crée une nouvelle commande
 * @param type Correspond au type général de la commande
 * @param argc Nombre de paramètres de la cmd
 * @param chain La chaîne de tokens liée à la commande 
 * @return Elle renvoie une nouvelle commande
 */
command_t *generate_cmd(command_t cmd, command_type_t type, int argc, tok_chain *chain);

/** 
 * à rédiger ...
 */
command_t *append_cmd(command_t *cmd, command_type_t type, int argc, tok_chain *chain);

/**
 * @brief Cette fonction parse une chaîne de caractères passée à MiShell
 * @param line La chaîne de caractères à parser
 * @return Elle renvoie les caractéristiques de la commande parsée
 */
command_t *parser(tok_chain *chain);

/**
 * @brief Libère la mémoire allouée pour le struct command_t passé en argument
 * @param cmd La commande à libérer
 */
void free_command(command_t *cmd);

/**
 * à rédiger
 */
void print_cmd(command_t *cmd);

#endif
