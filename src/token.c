#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "token.h"

tok_chain *create_tok_chain(tok_type type, char *value) {
    tok_chain *new_tok_ch = malloc(sizeof(tok_chain));
    
    new_tok_ch->type = type;

    new_tok_ch->value = malloc(sizeof(char) * (strlen(value)+1));
    strcpy(new_tok_ch->value, value); // On copie pour éviter les problèmes.
    // Attention quand ça va free si NULL.

    new_tok_ch->next = NULL;
    return new_tok_ch;
}

void append_tok_chain(tok_chain *chain, tok_type type, char *value) {
    if (chain->next == NULL) {
        tok_chain *new_tok_ch = create_tok_chain(type, value);
        chain->next = new_tok_ch;    
    } else {
        append_tok_chain(chain->next, type, value);
    }    
}

void free_tok_chain(tok_chain *chain) {
    if (chain != NULL) {
        if (chain->value != NULL) {
            free(chain->value); // A cause du strcpy, on doit libérer.
        }
        free_tok_chain(chain->next);
        free(chain);
    }
}

void print_tok_chain(tok_chain *chain) {
    if (chain != NULL) {
        if (chain->next != NULL) { // Pas la fin
            printf("%s, ", chain->value);
        } else {
            printf("%s.\n", chain->value);
        }
        print_tok_chain(chain->next);
    }
}
