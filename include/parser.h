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
    struct _command_t *prev;
    struct _command_t *next;  
} command_t;

/**
 * @brief Crée une nouvelle commande
 * @param type Correspond au type général de la commande
 * @param argc Nombre de paramètres de la cmd
 * @param chain Chaîne de tokens liée à la commande 
 * @return Renvoie une nouvelle commande
 */
command_t *create_cmd(command_type_t type, int argc, tok_chain *chain);

/** 
 * @brief Ajoute un élément à la chaîne de commande
 * @param cmd Chaîne à laquelle il faut ajouter
 * @param type Type de la nouvelle cmd
 * @param argc Nombre d'argument de la nouvelle cmd
 * @param chain Chaîne de token qui sera transformée en la nouvelle cmd 
 */
command_t *append_cmd(command_t *cmd, command_type_t type, int argc, tok_chain *chain);

/**
 * @brief Fonction auxiliaire et récursive de free_command. A ne pas utiliser.
 * @param cmd Commande à libérer
 */
void free_command_aux(command_t *cmd);

/**
 * @brief Libère la mémoire allouée pour le struct command_t passé en argument
 * @param cmd Commande à libérer
 */
void free_command(command_t *cmd);

/**
 * @brief Simple fonction d'affichage de cmd
 * @param cmd Commande à afficher
 */
void print_cmd(command_t *cmd);

/**
 * @brief Parse une chaîne de caractères passée à MiShell
 * @param line Chaîne de caractères à parser
 * @return Renvoie les caractéristiques de la commande parsée
 */
command_t *parser(tok_chain *chain);

#endif
