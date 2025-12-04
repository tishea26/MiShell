#include "funcC.h"

// Helper function to read a single line from a specified /proc/sys/kernel/ file
int get_short_info(char *filename, char *buffer, size_t size){
    char filepath[256];
    snprintf(filepath, sizeof(filepath), "/proc/sys/kernel/%s", filename);
    FILE *file = fopen(filepath, "r");
    if(!file){
        return 0;
    }

    char info[256];
    if(fgets(info, sizeof(info), file) == NULL){
        fclose(file);   
        return 0;
    }
    info[strcspn(info, "\n")] = 0;
    strncpy(buffer, info, size);   
    fclose(file);
    return 1;
}

int get_hostname(char *buffer, size_t size){
    return get_short_info("hostname", buffer, size);
}

int get_kernel_version(char *buffer, size_t size){
    return get_short_info("osrelease", buffer, size);
}