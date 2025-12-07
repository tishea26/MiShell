#include "funcC.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>

int test_get_hostname(){
    char hostname[256];
    if(get_hostname(hostname, sizeof(hostname)) != 1){
        return 0;
    }
    char *env_hostname = getenv("HOSTNAME");
    if(env_hostname == NULL){
        // Si HOSTNAME n'est pas défini, on considère le test comme non concluant
        printf("Variable d'environnement HOSTNAME non définie, test ignoré.\n");
        return 1;
    }
    if(strcmp(hostname, env_hostname) != 0){
        printf("Attendu: %s, Obtenu: %s\n", env_hostname, hostname);
        return 0;
    }
    return 1;
}

int test_get_kernel_version(){
    char kernel_version[256];
    if(get_kernel_version(kernel_version, sizeof(kernel_version)) != 1){
        return 0;
    }
    FILE *fp = popen("uname -r", "r");
    if(!fp){
        printf("Impossible d'exécuter uname -r\n");
        return 0;
    }
    char expected_version[256];
    if(fgets(expected_version, sizeof(expected_version), fp) == NULL){
        pclose(fp);
        return 0;
    }
    expected_version[strcspn(expected_version, "\n")] = 0;
    pclose(fp);
    if(strcmp(kernel_version, expected_version) != 0){
        printf("Attendu: %s, Obtenu: %s\n", expected_version, kernel_version);
        return 0;
    }
    return 1;
}

int test_get_cpu_arch(){
    char cpu_arch[256];
    if(get_cpu_arch(cpu_arch, sizeof(cpu_arch)) != 1){
        printf("get_cpu_arch returned an error\n");
        return 0;
    }
    if(strlen(cpu_arch) == 0){
        printf("cpu_arch is empty\n");
        return 0;
    }
    // Vérifier que l'architecture détectée est valide
    if(strcmp(cpu_arch, "x86_64") != 0 && strcmp(cpu_arch, "x86") != 0 && strcmp(cpu_arch, "ARM or other") != 0){
        printf("Unkown arch detected: %s\n", cpu_arch);
        return 0;
    }
    return 1;
}

int test_get_system_time(){
    struct tm sys_time = get_system_time();
    time_t current_time = time(NULL);
    struct tm *local_time = localtime(&current_time);
    if(sys_time.tm_year != local_time->tm_year ||
       sys_time.tm_mon != local_time->tm_mon ||
       sys_time.tm_mday != local_time->tm_mday ||
       sys_time.tm_hour != local_time->tm_hour ||
       sys_time.tm_min != local_time->tm_min){
        printf("Mismatch in system time\n");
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
    if(test_get_cpu_arch()){
        printf("test_get_cpu_arch passed\n");
    } else {
        printf("test_get_cpu_arch failed\n");
    }
    if(test_get_system_time()){
        printf("test_get_system_time passed\n");
    } else {
        printf("test_get_system_time failed\n");
    }
    return 0;
}