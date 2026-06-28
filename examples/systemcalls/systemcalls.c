#include "systemcalls.h"

bool do_system(const char *cmd)
{
    int ret = system(cmd);

    if (ret == -1)
    {
        return false;
    }

    if (ret != 0)
    {
        return false;
    }

    return true;
}

bool do_exec(int count, ...)
{
    va_list args;
    va_start(args, count);

    char *command[count + 1];
    int i;

    for (i = 0; i < count; i++)
    {
        command[i] = va_arg(args, char *);
    }
    command[count] = NULL;

    pid_t pid = fork();

    if (pid == -1)
    {
        va_end(args);
        return false;
    }

    if (pid == 0)
    {
        execv(command[0], command);
        exit(EXIT_FAILURE);
    }

    int status;
    if (waitpid(pid, &status, 0) == -1)
    {
        va_end(args);
        return false;
    }

    va_end(args);

    return WIFEXITED(status) && (WEXITSTATUS(status) == 0);
}

bool do_exec_redirect(const char *outputfile, int count, ...)
{
    va_list args;
    va_start(args, count);

    char *command[count + 1];
    int i;

    for (i = 0; i < count; i++)
    {
        command[i] = va_arg(args, char *);
    }
    command[count] = NULL;

    pid_t pid = fork();

    if (pid == -1)
    {
        va_end(args);
        return false;
    }

    if (pid == 0)
    {
        int fd = open(outputfile, O_WRONLY | O_CREAT | O_TRUNC, 0644);

        if (fd == -1)
        {
            exit(EXIT_FAILURE);
        }

        if (dup2(fd, STDOUT_FILENO) == -1)
        {
            close(fd);
            exit(EXIT_FAILURE);
        }

        close(fd);

        execv(command[0], command);
        exit(EXIT_FAILURE);
    }

    int status;
    if (waitpid(pid, &status, 0) == -1)
    {
        va_end(args);
        return false;
    }

    va_end(args);

    return WIFEXITED(status) && (WEXITSTATUS(status) == 0);
}