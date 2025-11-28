#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lexer.h"

tok_chain *create_tok_chain(tok_type type, char *value) {
    tok_chain *new_tok_ch = malloc(sizeof(tok_chain));
    
    new_tok_ch->type = type;

    new_tok_ch->value = malloc(sizeof(char) * (strlen(value)+1));
    strcpy(new_tok_ch->value, value); // On copie pour éviter les problèmes.
    // Attention quand ça va free si NULL.

    new_tok_ch->next = NULL;
    return new_tok_ch;
}

tok_chain *append_tok_chain(tok_chain *chain, tok_type type, char *value) {
    if (chain == NULL) {
        return create_tok_chain(type, value); // Si la chaîne ne pointe vers rien, on la crée.
    } else {
        // On recherche la fin de la chaîne
        tok_chain *chain_save = chain;
        while (chain_save->next != NULL) {
            chain_save = chain_save->next;
        }

        // On ajoute au bon endroit
        tok_chain *new_tok_ch = create_tok_chain(type, value);
        chain_save->next = new_tok_ch;

        // On renvoie
        return chain;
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

tok_chain *lexer(char *line) {
    int i = 0;
    tok_chain *chain = create_tok_chain(ARG, "Start");

    // Pour le moment, c'est ma condition de fin mais ça risque de bug...
    while (line[i] != '\0') {
        // Petit print des familles
        printf("On lit: %c\n", line[i]);

        // Détection de caractères spéciaux 
        if (line[i] == '|' || line[i] == '<' || line[i] == '>') {
            switch (line[i]) {
            case '|':
                /* code */
                append_tok_chain(chain, PIPE, "|");
                break;
            case '<':
                append_tok_chain(chain, REDIRECT_IN, "<");
                break;
            case '>':
                append_tok_chain(chain, REDIRECT_OUT, ">");
                break;

            default:
                i--; // On a rien lu donc on ne devra pas décaler juste après
                break;
            }
            i++; // Décalage du curseur, celui-ci est annulé si rien n'est lu.
        } else {
            // On ignore les espaces et tabulations
            while (line[i] == ' ' || line[i] == '\t') {
                i++;
            }

            // Détection d'arguments
        }
        
        
        
    }

    return chain;
}
