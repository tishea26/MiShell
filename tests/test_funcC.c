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
    int hours, minutes, seconds;
    get_system_time(&hours, &minutes, &seconds);
    struct tm *local_time;
    time_t current_time = time(NULL);
    local_time = localtime(&current_time);
    
    if(hours < 0 || hours > 23){
        printf("Heures invalides: %d\n", hours);
        return 0;
    }
    if(minutes < 0 || minutes > 59){
        printf("Minutes invalides: %d\n", minutes);
        return 0;
    }
    if(seconds < 0 || seconds > 59){
        printf("Secondes invalides: %d\n", seconds);
        return 0;
    }   
    if(hours != local_time->tm_hour || minutes != local_time->tm_min || seconds != local_time->tm_sec){
        printf("Attendu: %02d:%02d:%02d, Obtenu: %02d:%02d:%02d\n", local_time->tm_hour, local_time->tm_min, local_time->tm_sec, hours, minutes, seconds);
        return 0;
    }
    return 1;
}

// Function to get uptime in minutes from the system command
int get_uptime_from_cmd(int *days, int *hours, int *minutes){ 
    FILE *fp = popen("uptime", "r");
    if (!fp) return 0;
    char buffer[256];
    if (fgets(buffer, sizeof(buffer), fp)) {
        char *up_ptr = strstr(buffer, " up ");
        if (up_ptr) {
            up_ptr += 4; // Move past " up "
            int d = 0, h = 0, m = 0;
            if (sscanf(up_ptr, "%d days, %d:%d", &d, &h, &m) == 3) {
                *days = d;
                *hours = h;
                *minutes = m;
                pclose(fp);
                return 1;
            } else if (sscanf(up_ptr, "%d days", &d) == 1) {
                *days = d;
                *hours = 0;
                *minutes = 0;
                pclose(fp);
                return 1;
            } else if (sscanf(up_ptr, "%d:%d", &h, &m) == 2) {
                *days = 0;
                *hours = h;
                *minutes = m;
                pclose(fp);
                return 1;
            }
        }
    }
    pclose(fp);
    return 0;
}

int test_get_uptime(){
    int days, hours, minutes;
    int days_cmd, hours_cmd, minutes_cmd;
    int success = get_uptime_from_cmd(&days_cmd, &hours_cmd, &minutes_cmd);
    if(success == 0){
        printf("Erreur lors de l'obtention de l'uptime via la commande système\n");
        return 0;
    }
    if(get_uptime(&days, &hours, &minutes) != 1){
        return 0;
    }
    if(days < 0 || hours < 0 || hours > 23 || minutes < 0 || minutes > 59){
        printf("Uptime values invalides: %d days, %d hours, %d minutes\n", days, hours, minutes);
        return 0;
    }
    return 1;
}

// Function to get load averages from the system command
int get_load_average_from_cmd(double *load1, double *load5, double *load15){
    FILE *fp = popen("cat /proc/loadavg", "r");
    if (!fp) return 0;
    if (fscanf(fp, "%lf %lf %lf", load1, load5, load15) != 3) {
        pclose(fp);
        return 0;
    }
    pclose(fp);
    return 1;
}

int test_get_load_average(){
    double load1, load5, load15;
    double load1_cmd, load5_cmd, load15_cmd;
    int success = get_load_average_from_cmd(&load1_cmd, &load5_cmd, &load15_cmd);
    if(success == 0){
        printf("Erreur lors de l'obtention des load averages via la commande système\n");
        return 0;
    }
    if(get_load_average(&load1, &load5, &load15) != 1){
        return 0;
    }
    if(load1 < 0 || load5 < 0 || load15 < 0){
        printf("Load averages invalides: %.2f, %.2f, %.2f\n", load1, load5, load15);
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
    if(test_get_uptime()){
        printf("test_get_uptime passed\n");
    } else {
        printf("test_get_uptime failed\n");
    }
    if(test_get_load_average()){
        printf("test_get_load_average passed\n");
    } else {
        printf("test_get_load_average failed\n");
    }
    myinfo();
    if(myenv("self")){
        printf("myenv executed successfully\n");
    } else {
        printf("myenv execution failed\n");
    }
    if(mymaps("self")){
        printf("mymaps executed successfully\n");
    } else {
        printf("mymaps execution failed\n");
    }
    if(mydump("self", "0x400000", "0x401000", stdout)){
        printf("mydump executed successfully\n");
    } else {
        printf("mydump execution failed\n");
    }
    if(mylof("self")){
        printf("mylof executed successfully\n");
    } else {
        printf("mylof execution failed");
    }

    return 0;
}