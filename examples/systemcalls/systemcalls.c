#include "systemcalls.h"
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <stdarg.h>
#include <stdio.h>

bool do_system(const char *cmd)
{
    int status = system(cmd);

    if (status == -1) {
        return false;
    }

    return WIFEXITED(status) && WEXITSTATUS(status) == 0;
}

bool do_exec(int count, ...)
{
    va_list args;
    va_start(args, count);

    char *argv[count + 1];

    for (int i = 0; i < count; i++) {
        argv[i] = va_arg(args, char *);
    }
    argv[count] = NULL;

    va_end(args);

    fflush(stdout);

    pid_t pid = fork();

    if (pid < 0) {
        return false;
    }

    if (pid == 0) {
        execv(argv[0], argv);
        exit(EXIT_FAILURE);
    }

    int status;
    if (waitpid(pid, &status, 0) == -1) {
        return false;
    }

    return WIFEXITED(status) && WEXITSTATUS(status) == 0;
}

bool do_exec_redirect(const char *outputfile, int count, ...)
{
    va_list args;
    va_start(args, count);

    char *argv[count + 1];

    for (int i = 0; i < count; i++) {
        argv[i] = va_arg(args, char *);
    }
    argv[count] = NULL;

    va_end(args);

    fflush(stdout);

    pid_t pid = fork();

    if (pid < 0) {
        return false;
    }

    if (pid == 0) {
        int fd = open(outputfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);

        if (fd == -1) {
            exit(EXIT_FAILURE);
        }

        if (dup2(fd, STDOUT_FILENO) == -1) {
            close(fd);
            exit(EXIT_FAILURE);
        }

        close(fd);

        execv(argv[0], argv);
        exit(EXIT_FAILURE);
    }

    int status;
    if (waitpid(pid, &status, 0) == -1) {
        return false;
    }

    return WIFEXITED(status) && WEXITSTATUS(status) == 0;
}