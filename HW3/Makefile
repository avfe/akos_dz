CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11
PICFLAGS = -fPIC

TARGET = program
STATIC_LIB = libstatic.a
SHARED_LIB = libdynamic.so
PRELOAD_LIB = libinterpose.so

.PHONY: all run run-load clean

all: $(TARGET) $(PRELOAD_LIB)

$(TARGET): program.o wrap.o $(STATIC_LIB) $(SHARED_LIB)
	$(CC) $(CFLAGS) -o $@ program.o wrap.o -L. -lstatic -ldynamic -lm -Wl,--wrap=fred -Wl,--wrap=john -Wl,-rpath,'$$ORIGIN'

$(STATIC_LIB): fred.o john.o
	ar rcs $@ $^

$(SHARED_LIB): bill.o sam.o
	$(CC) -shared -o $@ $^ -lm

$(PRELOAD_LIB): preload.o
	$(CC) -shared -o $@ $^

program.o: program.c lib.h
	$(CC) $(CFLAGS) -c -o $@ program.c

wrap.o: wrap.c
	$(CC) $(CFLAGS) -c -o $@ wrap.c

fred.o: fred.c lib.h
	$(CC) $(CFLAGS) -c -o $@ fred.c

john.o: john.c lib.h
	$(CC) $(CFLAGS) -c -o $@ john.c

bill.o: bill.c lib.h
	$(CC) $(CFLAGS) $(PICFLAGS) -c -o $@ bill.c

sam.o: sam.c lib.h
	$(CC) $(CFLAGS) $(PICFLAGS) -c -o $@ sam.c

preload.o: preload.c
	$(CC) $(CFLAGS) $(PICFLAGS) -c -o $@ preload.c

run: $(TARGET)
	./$(TARGET)

run-load: $(TARGET) $(PRELOAD_LIB)
	LD_PRELOAD=./$(PRELOAD_LIB) ./$(TARGET)

clean:
	rm -f *.o *.a *.so $(TARGET)
