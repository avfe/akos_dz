#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

#define BUFFER_SIZE 4096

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
    if (argc != 2) {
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

    off_t middle = file_stat.st_size / 2;
    if (lseek(fd, middle, SEEK_SET) == (off_t)-1) {
        close(fd);
        return 1;
    }

    char buffer[BUFFER_SIZE];
    ssize_t bytes_read;
    int printing = 1;

    while (printing && (bytes_read = read(fd, buffer, sizeof(buffer))) > 0) {
        ssize_t output_size = 0;

        while (output_size < bytes_read && buffer[output_size] != '\n') {
            ++output_size;
        }
        if (output_size < bytes_read && buffer[output_size] == '\n') {
            ++output_size;
            printing = 0;
        }

        if (write_all(STDOUT_FILENO, buffer, (size_t)output_size) != 0) {
            close(fd);
            return 1;
        }
    }

    if (bytes_read < 0) {
        close(fd);
        return 1;
    }

    close(fd);
    return 0;
}
