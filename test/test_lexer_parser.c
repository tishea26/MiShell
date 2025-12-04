#include <stdio.h>
#include "parser.h"

#define DEBUG 1

int main(void) {
    printf("Début test Lexer/Parser...\n");
    // Commande simple
    tok_chain *chaine0 = create_tok_chain(ARG, "ls");
    append_tok_chain(chaine0, ARG, "-l");
    if (DEBUG) print_tok_chain(chaine0);

    // Pipe
    tok_chain *chaine1 = create_tok_chain(ARG, "cmd1");
    append_tok_chain(chaine1, PIPE, "|");
    append_tok_chain(chaine1, ARG, "cmd2");
    if (DEBUG) print_tok_chain(chaine1);

    // Pipe vide
    tok_chain *chaine2 = create_tok_chain(ARG, "cmd1");
    append_tok_chain(chaine2, PIPE, "|");
    append_tok_chain(chaine2, PIPE, "|");
    if (DEBUG) print_tok_chain(chaine2);

    // Append depuis NULL
    tok_chain *chaine3 = NULL;
    chaine3 = append_tok_chain(chaine3, ARG, "Hello");
    chaine3 = append_tok_chain(chaine3, REDIRECT_IN, "<");
    chaine3 = append_tok_chain(chaine3, ARG, "World");
    if (DEBUG) print_tok_chain(chaine3);

    tok_chain *lexed_line0 = lexer("ls -l");
    if (DEBUG) print_tok_chain(lexed_line0);
    tok_chain *lexed_line1 = lexer("cmd0 | cmd1");
    if (DEBUG) print_tok_chain(lexed_line1);
    tok_chain *lexed_line2 = lexer("cmd0 < cmd1 | cmd2 > cmd3");
    if (DEBUG) print_tok_chain(lexed_line2);
    tok_chain *lexed_line3 = lexer("cmd0 | cmd1 | cmd2");
    if (DEBUG) print_tok_chain(lexed_line3);

    command_t *cmd0 = parser(lexed_line0);
    if (DEBUG) print_cmd(cmd0);
    command_t *cmd1 = parser(lexed_line1);
    if (DEBUG) print_cmd(cmd1);
    command_t *cmd2 = parser(lexed_line2);
    if (DEBUG) print_cmd(cmd2);
    command_t *cmd3 = parser(lexed_line3);
    if (DEBUG) print_cmd(cmd3);

    // Libération
    free_tok_chain(chaine0);
    free_tok_chain(chaine1);
    free_tok_chain(chaine2);
    free_tok_chain(chaine3);

    free_command(cmd0);
    free_command(cmd1);
    free_command(cmd2);
    free_command(cmd3);

    free_tok_chain(lexed_line0);
    free_tok_chain(lexed_line1);
    free_tok_chain(lexed_line2);
    free_tok_chain(lexed_line3);

    // Fin
    printf("Fin test Lexer/Parser.\n");
    return 0;
}
