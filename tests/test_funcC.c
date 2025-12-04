#include "funcC.h"
#include <string.h>
#include <stdio.h>

int test_get_hostname(){
    char hostname[256];
    if(get_hostname(hostname, sizeof(hostname)) != 1){
        return 0;
    }
    if(strcmp(hostname, "fedora") != 0){
        return 0;
    }
    return 1;
}

int test_get_kernel_version(){
    char kernel_version[256];
    if(get_kernel_version(kernel_version, sizeof(kernel_version)) != 1){
        return 0;
    }
    if(strcmp(kernel_version, "6.17.8-300.fc43.x86_64") != 0){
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
    if(test_get_kernel_version()){
        printf("test_get_kernel_version passed\n");
    } else {
        printf("test_get_kernel_version failed\n");
    }
    return 0;
}