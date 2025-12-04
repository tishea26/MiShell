#include "funcC.h"
#include <string.h>

int test_get_hostname(){
    char *hostname = get_hostname();
    if(!hostname){
        return 0;
    }
    if(strcmp(hostname, "louis") == 0){
        return 0;
    }
    return 1;
}

int main(){
    if(test_get_hostname()){
        printf("test_get_hostname passed\n");
    } else {
        printf("test_get_hostname failed\n");
    }
    return 0;
}