#include <regex.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Buffer {
    char *data;
    size_t length;
    size_t capacity;
};

static int ensure_capacity(struct Buffer *buffer, size_t extra)
{
    size_t required;
    size_t capacity;
    char *data;

    if (extra > SIZE_MAX - buffer->length - 1) {
        return -1;
    }

    required = buffer->length + extra + 1;
    if (required <= buffer->capacity) {
        return 0;
    }

    capacity = buffer->capacity == 0 ? 64 : buffer->capacity;
    while (capacity < required) {
        if (capacity > SIZE_MAX / 2) {
            capacity = required;
            break;
        }
        capacity *= 2;
    }

    data = realloc(buffer->data, capacity);
    if (data == NULL) {
        return -1;
    }

    buffer->data = data;
    buffer->capacity = capacity;
    return 0;
}

static int append_text(struct Buffer *buffer, const char *text, size_t length)
{
    if (ensure_capacity(buffer, length) != 0) {
        return -1;
    }

    memcpy(buffer->data + buffer->length, text, length);
    buffer->length += length;
    buffer->data[buffer->length] = '\0';

    return 0;
}

int main(int argc, char *argv[])
{
    regex_t regex;
    struct Buffer result = {NULL, 0, 0};
    const char *cursor;
    const char *replacement;
    size_t replacement_length;
    int status;
    int finished = 0;

    if (argc != 4) {
        return 1;
    }

    if (regcomp(&regex, argv[1], REG_EXTENDED) != 0) {
        return 1;
    }

    cursor = argv[2];
    replacement = argv[3];
    replacement_length = strlen(replacement);

    while (!finished) {
        regmatch_t match = {0};
        size_t prefix_length;
        size_t match_length;

        status = regexec(&regex, cursor, 1, &match, 0);
        if (status != 0) {
            break;
        }

        prefix_length = (size_t)match.rm_so;
        match_length = (size_t)(match.rm_eo - match.rm_so);

        if (append_text(&result, cursor, prefix_length) != 0 ||
            append_text(&result, replacement, replacement_length) != 0) {
            free(result.data);
            regfree(&regex);
            return 1;
        }

        cursor += match.rm_eo;
        if (match_length == 0) {
            if (*cursor == '\0') {
                finished = 1;
                break;
            }
            if (append_text(&result, cursor, 1) != 0) {
                free(result.data);
                regfree(&regex);
                return 1;
            }
            ++cursor;
        }
    }

    if (!finished && status != REG_NOMATCH) {
        free(result.data);
        regfree(&regex);
        return 1;
    }

    if (append_text(&result, cursor, strlen(cursor)) != 0) {
        free(result.data);
        regfree(&regex);
        return 1;
    }

    printf("%s\n", result.data);

    free(result.data);
    regfree(&regex);
    return 0;
}
