#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>

#include "parser.h"
#include "funcB.h" 
#include "funcC.h"

#define PROMPT "Mishell> "
#define MAX_LINE_LEN 4096                              //utile si on utilise fgets


//Evite que Ctrl+C tue le shell lui-meme.

static void handle_sigint(int sig)
{
    (void)sig; // eviter warning
    write(STDOUT_FILENO, "\n" PROMPT, sizeof("\n" PROMPT) - 1);
}

//Renvoie 1 si les built-ins gérés; 0 sinon 
static int handle_builtin(command_t *cmd) {
    if (!cmd || !cmd->argv || !cmd->argv[0]) return 0;

    const char *name = cmd->argv[0];

    if (strcmp(name, "myinfo") == 0) {
        if (cmd->argc != 1) {
            fprintf(stderr, "Usage: myinfo\n");
        } else {
            myinfo();
        }
        return 1;
    }

    if (strcmp(name, "myenv") == 0) {
        if (cmd->argc != 2) {
            fprintf(stderr, "Usage: myenv <pid>\n");
        } else {
            if (!myenv(cmd->argv[1])) fprintf(stderr, "myenv failed\n");
        }
        return 1;
    }

    if (strcmp(name, "mymaps") == 0) {
        if (cmd->argc != 2) {
            fprintf(stderr, "Usage: mymaps <pid>\n");
        } else {
            if (!mymaps(cmd->argv[1])) fprintf(stderr, "mymaps failed\n");
        }
        return 1;
    }
    /*
    if (strcmp(name, "mydump") == 0) {
        if (cmd->argc != 4) {
            fprintf(stderr, "Usage: mydump <pid> <start> <end>\n");
        } else {
            if (!mydump(cmd->argv[1], cmd->argv[2], cmd->argv[3], stdout))
                fprintf(stderr, "mydump failed\n");
        }
        return 1;
    }*/

    // not a built-in
    return 0;
}


/*-----------------Boucle principale--------------------*/

int main(void){
    char *line = NULL;        // buffer pour getline()
    size_t buf_size = 0;      // taille allouée par getline()
    ssize_t line_len;         // longueur lue


    command_t *cmd = NULL;               //structure de commande retournée par le parseur  
    int should_exit = 0;

    /* Installer le handler SIGINT (Ctrl+C) */
    if (signal(SIGINT, handle_sigint) == SIG_ERR) {
        perror("signal");
    }


    while (!should_exit) {
        /* 1) Afficher le prompt */
        fputs(PROMPT, stdout);
        fflush(stdout);



        /* 2) lire une ligne */
        line_len = getline(&line, &buf_size, stdin);

        if(line_len==-1){               //ctrl+D -> line_len = -1 -> feof(stdin)=1 -> break
            if(feof(stdin)){
                printf("\nFin du mini-shell \n");
            } else {
                perror("error getline");
            }
            break;                                            // sortir de la boucle => fin du programme
        }

       /* 3) Nettoyer la ligne (enlever '\n') */
        if (line_len > 0 && line[line_len - 1] == '\n') {
            line[line_len - 1] = '\0';
        }    


         /* 4) Ignorer les lignes vides ou uniquement espaces */
        char *p = line;
        while (*p == ' ' || *p == '\t') p++;       //TAB
        if (*p == '\0') {
            // ligne vide → retour au début de la boucle
            continue;
        }           



        /* 5) Parser la ligne */
        tok_chain *chain = lexer(p);
        cmd = parser(chain);                      
        //print_cmd(cmd);
        if (cmd == NULL) {                          
            fprintf(stderr, "Erreur: commande invalide\n");
            continue;
        }
        
        free_tok_chain(chain);

        /* 6) Vérification de la commande de sortie (ex: "fin") */
        if (cmd->type == CMD_EXIT) {                                      
            should_exit = 1;
            free_command(cmd);
            cmd = NULL;
            continue;
        }               

        /*6) Exécution des commandes internes */
        if (handle_builtin(cmd)) {
            free_command(cmd);
            cmd = NULL;
            continue;               // built-in handled; on ignore l'éxécuteur des commandes externes
        }


        /* 7) Exécution des commandes externes (funcB) */
        int status = run_command_list(cmd);                     
        (void)status; 



        /* 8) Libérer la structure de commande */
        free_command(cmd);
        cmd = NULL;
    }

    /* 9) Libérer les ressources restantes avant de quitter */
    free(line);
    



    return 0;



}