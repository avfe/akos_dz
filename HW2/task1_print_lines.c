#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

#define BUFFER_SIZE 4096

static int parse_positive_long(const char *text, long *result)
{
    char *end = NULL;
    long value;

    errno = 0;
    value = strtol(text, &end, 10);
    if (errno != 0 || end == text || *end != '\0' || value <= 0) {
        return -1;
    }

    *result = value;
    return 0;
}

static int write_all(int fd, const char *buffer, size_t size)
{
    size_t written = 0;

    while (written < size) {
        ssize_t result = write(fd, buffer + written, size - written);
        if (result < 0) {
            return -1;
        }
        written += (size_t)result;
    }

    return 0;
}

int main(int argc, char *argv[])
{
    if (argc != 4) {
        return 1;
    }

    long start_line;
    long lines_to_print;
    if (parse_positive_long(argv[2], &start_line) != 0 ||
        parse_positive_long(argv[3], &lines_to_print) != 0) {
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);
    if (fd < 0) {
        return 1;
    }

    struct stat file_stat;
    if (fstat(fd, &file_stat) != 0) {
        close(fd);
        return 1;
    }

    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;
    long current_line = 1;
    long printed_lines = 0;

    while (printed_lines < lines_to_print &&
           (bytes_read = read(fd, buffer, sizeof(buffer))) > 0) {
        ssize_t segment_start = -1;

        for (ssize_t i = 0; i < bytes_read; ++i) {
            if (current_line >= start_line && printed_lines < lines_to_print) {
                if (segment_start < 0) {
                    segment_start = i;
                }
            }

            if (buffer[i] == '\n') {
                if (segment_start >= 0) {
                    if (write_all(STDOUT_FILENO, buffer + segment_start,
                                  (size_t)(i - segment_start + 1)) != 0) {
                        close(fd);
                        return 1;
                    }
                    segment_start = -1;
                    ++printed_lines;
                }
                ++current_line;
            }
        }

        if (segment_start >= 0) {
            if (write_all(STDOUT_FILENO, buffer + segment_start,
                          (size_t)(bytes_read - segment_start)) != 0) {
                close(fd);
                return 1;
            }
        }
    }

    if (bytes_read < 0) {
        close(fd);
        return 1;
    }

    close(fd);
    return 0;
}
