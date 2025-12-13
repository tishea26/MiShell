#ifndef FUNCC_H
#define FUNCC_H

#include <string.h>
#include <stdio.h>
#include <time.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <stdlib.h>
#include <dirent.h>

//These functions implement the C part functionalities

/**
 * @brief Reads /proc/sys/kernel/hostname to get the system hostname.
 * 
 * @param buffer A pointer to a buffer where the hostname will be stored.
 * @param size The size of the buffer.
 * @return An integer indicating success (1) or failure (0).
 */
int get_hostname(char *buffer, size_t size);

/**
 * @brief Reads /proc/sys/kernel/osrelease to get the kernel version.
 * @param buffer A pointer to a buffer where the kernel version will be stored.
 * @param size The size of the buffer.
 * @return An integer indicating success (1) or failure (0).
 */
int get_kernel_version(char *buffer, size_t size);

/**
 * @brief Reads /proc/cpuinfo to get the CPU architecture.
 * @param buffer A pointer to a buffer where the CPU architecture will be stored.
 * @param size The size of the buffer.
 * @return An integer indicating success (1) or failure (0).
 */
int get_cpu_arch(char *buffer, size_t size);

/**
 * @brief Gets the current system time.
 * @param hours Pointer to an integer to store the current hour.
 * @param minutes Pointer to an integer to store the current minute.
 * @param seconds Pointer to an integer to store the current second.
 * @return An integer indicating success (1) or failure (0).
 */
int get_system_time(int *hours, int *minutes, int *seconds);

/**
 * @brief Reads /proc/uptime to get the system uptime.
 * @param days Pointer to an integer to store the number of days.
 * @param hours Pointer to an integer to store the number of hours.
 * @param minutes Pointer to an integer to store the number of minutes.
 * @return An integer indicating success (1) or failure (0).
 */
int get_uptime(int *days, int *hours, int *minutes);

/**
 * @brief Reads /proc/loadavg to get the system load averages.
 * @param load1 Pointer to a double to store the 1-minute load average.
 * @param load5 Pointer to a double to store the 5-minute load average.
 * @param load15 Pointer to a double to store the 15-minute load average.
 * @return An integer indicating success (1) or failure (0).
 */
int get_load_average(double *load1, double *load5, double *load15);

/**
 * @brief Displays system information including hostname, kernel version, CPU architecture, uptime, and load averages.
 * with the format:
 * <hostname> <kernel-version> <architecture>
 * <time> up <days> days, <hh>:<mm>
 * Load : <1-min> - <5-min> - <15-min>
 */
void myinfo();

/**
 * @brief Displays the environment variables along with the current process ID by reading /proc/[pid]/environ.
 * @param pid A string representing the current process ID.
 * @return An integer indicating success (1) or failure (0).
 */
int myenv(char *pid);

/**
 * @brief Displays memory mapping information for the specified process ID by reading /proc/[pid]/maps.
 * @param pid A string representing the process ID.
 * @return An integer indicating success (1) or failure (0).
 */
int mymaps(char *pid);

/**
 * @brief Dumps the memory content of a specified process between given start and end addresses to the provided output file.
 * @param pid A string representing the process ID.
 * @param start A string representing the start address.
 * @param end A string representing the end address.
 * @param output A FILE pointer to the output file where the memory dump will be written.
 * @return An integer indicating success (1) or failure (0).
 */
int mydump(char* pid, char *start, char *end, FILE *output);

/**
 * @brief Displays the list of open files for the specified process ID by reading /proc/[pid]/fd.
 * @param pid A string representing the process ID.
 * @return An integer indicating success (1) or failure (0).
 */
int mylof(char *pid);

#endif  
