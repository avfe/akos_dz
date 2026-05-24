#define _POSIX_C_SOURCE 200809L

#include <ctype.h>
#include <errno.h>
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

struct Command {
    char *buffer;
    char **argv;
};

static char *copy_string(const char *text)
{
    size_t length = strlen(text);
    char *copy = malloc(length + 1);

    if (copy == NULL) {
        return NULL;
    }

    memcpy(copy, text, length + 1);
    return copy;
}

static size_t count_words(const char *text)
{
    size_t count = 0;
    int in_word = 0;

    while (*text != '\0') {
        if (isspace((unsigned char)*text)) {
            in_word = 0;
        } else if (!in_word) {
            in_word = 1;
            ++count;
        }
        ++text;
    }

    return count;
}

static void free_command(struct Command *command)
{
    free(command->argv);
    free(command->buffer);
    command->argv = NULL;
    command->buffer = NULL;
}

static int parse_command(const char *text, struct Command *command)
{
    size_t words = count_words(text);
    size_t index = 0;
    char *cursor;

    command->buffer = NULL;
    command->argv = NULL;

    if (words == 0) {
        return 0;
    }

    command->buffer = copy_string(text);
    command->argv = malloc((words + 1) * sizeof(command->argv[0]));
    if (command->buffer == NULL || command->argv == NULL) {
        free_command(command);
        return -1;
    }

    cursor = command->buffer;
    while (*cursor != '\0') {
        while (isspace((unsigned char)*cursor)) {
            *cursor = '\0';
            ++cursor;
        }

        if (*cursor == '\0') {
            break;
        }

        command->argv[index++] = cursor;

        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            ++cursor;
        }
    }

    command->argv[index] = NULL;
    return 0;
}

static int wait_for_process(pid_t pid)
{
    int status;

    while (waitpid(pid, &status, 0) < 0) {
        if (errno != EINTR) {
            return -1;
        }
    }

    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    }

    return 1;
}

static int run_command(const char *text)
{
    struct Command command;
    int pipefd[2];
    pid_t command_pid;
    pid_t wc_pid;
    int command_status;
    int wc_status;

    if (parse_command(text, &command) != 0) {
        return 1;
    }

    if (command.argv == NULL || command.argv[0] == NULL) {
        puts("0");
        return 0;
    }

    if (pipe(pipefd) != 0) {
        free_command(&command);
        return 1;
    }

    command_pid = fork();
    if (command_pid < 0) {
        close(pipefd[0]);
        close(pipefd[1]);
        free_command(&command);
        return 1;
    }

    if (command_pid == 0) {
        close(pipefd[0]);
        if (dup2(pipefd[1], STDOUT_FILENO) < 0) {
            _exit(1);
        }
        close(pipefd[1]);
        execvp(command.argv[0], command.argv);
        _exit(127);
    }

    wc_pid = fork();
    if (wc_pid < 0) {
        close(pipefd[0]);
        close(pipefd[1]);
        kill(command_pid, SIGTERM);
        wait_for_process(command_pid);
        free_command(&command);
        return 1;
    }

    if (wc_pid == 0) {
        close(pipefd[1]);
        if (dup2(pipefd[0], STDIN_FILENO) < 0) {
            _exit(1);
        }
        close(pipefd[0]);
        execlp("wc", "wc", "-c", (char *)NULL);
        _exit(127);
    }

    close(pipefd[0]);
    close(pipefd[1]);

    command_status = wait_for_process(command_pid);
    wc_status = wait_for_process(wc_pid);
    free_command(&command);

    return command_status == 0 && wc_status == 0 ? 0 : 1;
}

int main(int argc, char *argv[])
{
    int exit_status = 0;

    for (int i = 1; i < argc; ++i) {
        if (run_command(argv[i]) != 0) {
            exit_status = 1;
        }
    }

    return exit_status;
}
