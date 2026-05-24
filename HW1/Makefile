CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11

TARGETS = task1_swap task2_reverse_array task3_transpose_matrix task4_reverse_list

.PHONY: all clean

all: $(TARGETS)

task1_swap: task1_swap.c
	$(CC) $(CFLAGS) -o $@ $<

task2_reverse_array: task2_reverse_array.c
	$(CC) $(CFLAGS) -o $@ $<

task3_transpose_matrix: task3_transpose_matrix.c
	$(CC) $(CFLAGS) -o $@ $<

task4_reverse_list: task4_reverse_list.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f $(TARGETS)
