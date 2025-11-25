#include <stdio.h>
#include "fauxexecutor.h"

int execute_command(command_t *cmd) {
    printf("[EXECUTOR] J'exécute une commande type %d\n", cmd->type);
    return 0; // status OK
}
