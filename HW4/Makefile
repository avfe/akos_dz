CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11

TARGET = replace_regex

.PHONY: all clean

all: $(TARGET)

$(TARGET): replace_regex.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(TARGET)
