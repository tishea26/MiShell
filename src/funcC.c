#include "funcC.h"

//Helper function to read a single line from a specified /proc/sys/kernel/ file (whether osrelease or hostname)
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

int get_cpu_arch(char *buffer, size_t size){
    //Open the file
    FILE* file = fopen("/proc/cpuinfo","r");
    if(!file){
        return 0;
    }
    //Find the line with flags
    char line[1024];
    int found = 0;
    while(fgets(line,sizeof(line),file)){
        if(strncmp(line,"flags",5) == 0){
            //Find the correct flags for x86_64 or other architectures
            if(strstr(line," lm ")){
                strncpy(buffer, "x86_64", size - 1);
                buffer[size - 1] = '\0';
                found = 1;
            }
            else if(strstr(line," neon ") || strstr(line," V7 ") || strstr(line," Vfp ")){
                strncpy(buffer, "ARM or other", size - 1);
                buffer[size - 1] = '\0';
                found = 1;
            }
            else if(strstr(line," sse ") || strstr(line," sse2 ")){
                strncpy(buffer, "x86", size - 1);
                buffer[size - 1] = '\0';
                found = 1;
            }
            break;
        }
    }
    fclose(file);
    return found;
}

int get_system_time(int *hours, int *minutes, int *seconds){  
    time_t current_time = time(NULL);
    struct tm *local_time = localtime(&current_time);
    *hours = local_time->tm_hour;
    *minutes = local_time->tm_min;
    *seconds = local_time->tm_sec;
    if(*hours < 0 || *hours > 23 || *minutes < 0 || *minutes > 59 || *seconds < 0 || *seconds > 59){
        return 0;
    }
    return 1;
}

int get_uptime(int *days, int *hours, int *minutes){
    //Open the file
    FILE *file = fopen("/proc/uptime","r");
    if(!file){
        return 0;
    }

    //Get uptime in seconds
    double uptime_in_seconds;
    if(fscanf(file,"%lf", &uptime_in_seconds) != 1){
        fclose(file);
        return 0;
    }
    fclose(file);

    //Convert it in time_t (integer) then in struct tm
    time_t uptime_int = (time_t) uptime_in_seconds;
    struct tm uptime = *gmtime(&uptime_int);
    *days = uptime.tm_yday;
    *hours = uptime.tm_hour;
    *minutes = uptime.tm_min;
    return 1;
}

int get_load_average(double *load1, double *load5, double *load15){
    //Open the file
    FILE *file = fopen("/proc/loadavg","r");
    if(!file){
        fclose(file);
        return 0;
    }

    //Get the values 
    if(!fscanf(file,"%lf %lf %lf",load1,load5,load15)){
        fclose(file);
        return 0;
    }

    fclose(file);
    return 1;
}

void myinfo(){
    char hostname[256];
    char kernel_version[256];
    char cpu_arch[256];
    int days, hours, minutes;
    double load1, load5, load15;
    int sys_hours, sys_minutes, sys_seconds;

    if(!get_hostname(hostname, sizeof(hostname))){
        strncpy(hostname, "Unknown", sizeof(hostname));
    }
    if(!get_kernel_version(kernel_version, sizeof(kernel_version))){
        strncpy(kernel_version, "Unknown", sizeof(kernel_version));
    }
    if(!get_cpu_arch(cpu_arch, sizeof(cpu_arch))){
        strncpy(cpu_arch, "Unknown", sizeof(cpu_arch));
    }
    get_system_time(&sys_hours, &sys_minutes, &sys_seconds);
    if(!get_uptime(&days, &hours, &minutes)){
        days = hours = minutes = 0;
    }
    if(!get_load_average(&load1, &load5, &load15)){
        load1 = load5 = load15 = 0.0;
    }

    printf("%s %s %s\n", hostname, kernel_version, cpu_arch);
    printf("%02d:%02d:%02d up %d days, %02d:%02d\n", sys_hours, sys_minutes, sys_seconds, days, hours, minutes);
    printf("Load : %.2f - %.2f - %.2f\n", load1, load5, load15);
}

int myenv(char *pid){
    //Open the file
    char filepath[256];
    snprintf(filepath, sizeof(filepath), "/proc/%s/environ", pid);
    FILE *file = fopen(filepath, "r");
    if(!file){
        return 0;
    }
    char ch;
    while((ch = fgetc(file)) != EOF){
        if(ch == '\0'){
            putchar('\n');
        } else {
            putchar(ch);
        }
    }   
    fclose(file);
    return 1;
}

int mymaps(char *pid){
    //Open the file.
    char filepath[256];
    snprintf(filepath, sizeof(filepath), "/proc/%s/maps", pid);
    FILE *file = fopen(filepath,"r");
    if(!file){
        return 0;
    }

    // Variable to read each line and parse it
    char line[512];
    unsigned long int start, end;
    char perms[5], dev[6], path[256] = "";
    unsigned long int offset;
    unsigned long int inode;
    int alignment_col = 80; // Column where paths should start
    
    while(fgets(line,sizeof(line),file)){

        // Reset buffers for each line
        memset(path, 0, sizeof(path));
        memset(dev, 0, sizeof(dev));
        memset(perms, 0, sizeof(perms));
        start = 0;
        end = 0;
        offset = 0;
        inode = 0;
        
        // Parse the line - sscanf with proper field widths
        int parsed = sscanf(line, "%lx-%lx %4s %lx %5s %lu %255[^\n]", &start, &end, perms, &offset, dev, &inode, path);
        if(parsed < 6){
            continue; // Skip malformed lines
        }
        
        // Trim leading spaces from path
        char *trimmed_path = path;
        while (*trimmed_path == ' ') {
            trimmed_path++;
        }
        
        // Check if the region is suspicious and modify the path accordingly
        if((strlen(trimmed_path) == 0 && inode == 0) || strstr(perms,"rwx")){
            strcpy(trimmed_path, "[ * ] suspicious");
        }
        
        // Build the output line without the path
        char output_line[512] = "";
        snprintf(output_line, sizeof(output_line), "%lx-%lx %s %lu %s %lu", start, end, perms, offset, dev, inode);
        
        // Print the output line
        printf("%s", output_line);
        
        // Calculate padding to align paths
        int current_len = strlen(output_line);
        if(current_len < alignment_col){
            for(int i = 0; i < alignment_col - current_len; i++){
                putchar(' ');
            }
        } else {
            putchar(' ');
        }
        
        // Print the path
        printf("%s\n", trimmed_path);
    }

    fclose(file);
    return 1;
}

int mydump(char *pid, char *start, char *end, FILE *output){
    char filepath[256];
    snprintf(filepath,sizeof(filepath),"/proc/%s/mem", pid);
    int fd = open(filepath,O_RDONLY);
    if(fd == -1){
        perror("open");
        return 0;
    }

    //COnvert start and end into hexadecimal addresses
    off_t starthex, endhex;
    starthex = (off_t)strtoul(start,NULL,16);
    endhex = (off_t)strtoul(end,NULL,16);

    //Define the region's size and the buffer
    off_t size = endhex - starthex;
    if(size<=0){
        perror("negative or null size");
        close(fd);
        return 0;
    }

    char *buffer = malloc(size*sizeof(char));
    if(!buffer){
        perror("buffer is null");
        close(fd);
        return 0;
    }
    lseek(fd,starthex,SEEK_SET);
    ssize_t n = read(fd, buffer, size);

    //Write all in output
    fwrite(buffer,1 ,n,output);
    free(buffer);
    close(fd);
    return 1;
}

int mylof(char *pid){
    char filepath[256];
    snprintf(filepath,sizeof(filepath),"/proc/%s/fd",pid);
    DIR *dir = opendir(filepath);
    if(!dir){
        perror("opendir");
        return 0;
    }
    struct dirent *entry;
    char path[512], target[256];
    while((entry = readdir(dir)) != NULL){
        snprintf(path,sizeof(path),"/proc/%s/fd/%s",pid,entry->d_name);
        ssize_t len = readlink(path,target,sizeof(target)-1);
        if(len > 0){
            target[len] = '\0';
            if(target[0] != '/'){
                continue;
            }
            printf("%s\n", target);
        }
    }
    closedir(dir);
    return 1;   
}
