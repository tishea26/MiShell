#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>
#include <fcntl.h>
#include "executor.h"


int execute_funB(char **argv) {
    if (!argv || !argv[0]) {
        errno = EINVAL;
        return -1;
    }

    /* mypstree */
    if (strcmp(argv[0], "mypstree") == 0) {
        static char *pstree_argv[] = { "pstree", "-p", NULL };
        return exec_simple(pstree_argv, NULL, NULL);
    }

    /* mynetstat */
    if (strcmp(argv[0], "mynetstat") == 0) {
        static char *netstat_argv[] = { "netstat", "-tunap", NULL };
        return exec_simple(netstat_argv, NULL, NULL);
    }

    /* myarp */
    if (strcmp(argv[0], "myarp") == 0) {
        static char *arp_argv[] = { "arp", "-n", NULL };
        return exec_simple(arp_argv, NULL, NULL);
    }

    /* myexe */
    if (strcmp(argv[0], "myexe") == 0) {
        static char *exe_argv[] = {
            "sh",
            "-c",
            "find /usr/bin -type f -executable -print0 | "
            "xargs -0 file -b | grep ELF",
            NULL
        };
        return exec_simple(exe_argv, NULL, NULL);
    }

    /* myps = ps | awk */
    if (strcmp(argv[0], "myps") == 0) {
        static char *ps_argv[] = {
            "ps",
            "-eo",
            "pid,ppid,uid,vsz,rss,cmd",
            "--no-headers",
            NULL
        };

        static char *awk_argv[] = {
            "awk",
            "{ v += $4; r += $5; print $0 } "
            "END { printf(\"SUM VSZ=%d RSS=%d\\n\", v, r) }",
            NULL
        };

        return exec_pipeline(ps_argv, awk_argv, NULL, NULL);
    }

    errno = ENOENT;
    return -1;
}
