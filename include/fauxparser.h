#ifndef FPARSER_H
#define FPARSER_H

typedef enum {
    CMD_SIMPLE,
    CMD_EXIT
} command_type_t;

typedef struct {
    command_type_t type;
} command_t;

command_t* parse_line(const char *line);
void free_command(command_t *cmd);

#endif
