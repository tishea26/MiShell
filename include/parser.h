#ifndef PARSER_H
#define PARSER_H
#include "lexer.h"

typedef enum {
    CMD_SIMPLE,
    CMD_EXIT,
    CMD_ERROR // Equivalent au exit sauf qu'il est provoqué par une erreur. -> Possibilité de faire de la gestion
} command_type_t;

typedef struct {
    command_type_t type;
    tok_chain *chain;
} command_t;

/**
 * @brief Elle crée une nouvelle commande
 * @param type Correspond au type général de la commande
 * @return Elle renvoie une nouvelle commande
 */
command_t *create_cmd(command_type_t type);

/**
 * @brief Cette fonction parse une chaîne de caractères passée à MiShell
 * @param line La chaîne de caractères à parser
 * @return Elle renvoie les caractéristiques de la commande parsée
 */
command_t *parse_line(const char *line);

/**
 * @brief Libère la mémoire allouée pour le struct command_t passé en argument
 * @param cmd La commande à libérer
 */
void free_command(command_t *cmd);

#endif
