#include "funcC.h"


char *get_hostname(){
    //open the file
   FILE *file = fopen("/proc/sys/kernel/hostname", "r");
    if(!file){
        return NULL;
    }
    //read the hostname
    static char hostname[256];
    if(fgets(hostname, sizeof(hostname), file) == NULL){
        fclose(file); 
        return NULL;
    }
    //remove the newline character
    hostname[strcspn(hostname, "\n")] = 0;
    fclose(file);
    return hostname;
}