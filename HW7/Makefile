CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -pthread

TARGET = sum_threads

.PHONY: all clean

all: $(TARGET)

$(TARGET): sum_threads.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(TARGET)
