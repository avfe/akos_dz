CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11

TARGETS = task1_print_lines task2_middle_line

.PHONY: all clean

all: $(TARGETS)

task1_print_lines: task1_print_lines.c
	$(CC) $(CFLAGS) -o $@ $<

task2_middle_line: task2_middle_line.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(TARGETS)
