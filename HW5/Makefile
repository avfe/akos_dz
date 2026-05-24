CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11

TARGET = executer

.PHONY: all clean

all: $(TARGET)

$(TARGET): executer.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(TARGET)
