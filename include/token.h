#ifndef TOKEN_H
#define TOKEN_H

typedef enum {
    ARG,            // filename, etc.
    PIPE,           // |
    REDIRECT_IN,    // <
    REDIRECT_OUT,   // >
} tok_type;

typedef struct _tok_chain {
    tok_type type;
    char *value;
    struct _tok_chain *next;
} tok_chain;

tok_chain *create_tok_chain(tok_type type, char *value);
void free_tok_chain(tok_chain *chain);

#endif
