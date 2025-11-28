#include <stdio.h>
#include "lexer.h"

int main(void) {
    printf("Début test de la structure de chaîne de token...\n");
    tok_chain *chaine0 = create_tok_chain(ARG, "ls");
    append_tok_chain(chaine0, ARG, "-l");
    print_tok_chain(chaine0);

    tok_chain *chaine1 = create_tok_chain(ARG, "cmd1");
    append_tok_chain(chaine1, PIPE, "|");
    append_tok_chain(chaine1, ARG, "cmd2");
    print_tok_chain(chaine1);

    tok_chain *chaine2 = create_tok_chain(ARG, "cmd1");
    append_tok_chain(chaine2, PIPE, "|");
    append_tok_chain(chaine2, PIPE, "|");
    print_tok_chain(chaine2);

    tok_chain *chaine3 = NULL;
    chaine3 = append_tok_chain(chaine3, ARG, "Hello");
    chaine3 = append_tok_chain(chaine3, REDIRECT_IN, "<");
    chaine3 = append_tok_chain(chaine3, ARG, "World");
    print_tok_chain(chaine3);

    tok_chain *lexed_line0 = lexer("ls -l");
    print_tok_chain(lexed_line0);
    tok_chain *lexed_line1 = lexer("cmd0 | cmd1");
    print_tok_chain(lexed_line1);

    // Libération
    free_tok_chain(chaine0);
    free_tok_chain(chaine1);
    free_tok_chain(chaine2);
    free_tok_chain(chaine3);

    free_tok_chain(lexed_line0);
    free_tok_chain(lexed_line1);

    // Fin
    printf("Fin du test chaîne de token.\n");
    return 0;
}
