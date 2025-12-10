#ifndef LEXER_H
#define LEXER_H

#define MAX_PIPE 1
#define MAX_REDIRECT 2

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
tok_chain *append_tok_chain(tok_chain *chain, tok_type type, char *value);
void free_tok_chain(tok_chain *chain);
void print_tok_chain(tok_chain *chain);
tok_chain *lexer(const char *line);

#endif
