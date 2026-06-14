CC = gcc
CFLAGS = -std=c23 -Wall -Wextra -Wpedantic
EXE =
RM = rm -f

PROGRAMS = enlineas longitudes mayorlongitud todosiguales suma

ifeq ($(OS),Windows_NT)
EXE = .exe
RM = cmd /C del /Q /F
endif

.PHONY: all test clean

all: $(PROGRAMS)

test: StringTest
	./StringTest

StringTest: StringTest.o String.o
	$(CC) $(CFLAGS) -o StringTest StringTest.o String.o

enlineas: enlineas.o String.o
	$(CC) $(CFLAGS) -o enlineas enlineas.o String.o

longitudes: longitudes.o String.o
	$(CC) $(CFLAGS) -o longitudes longitudes.o String.o

mayorlongitud: mayorlongitud.o String.o
	$(CC) $(CFLAGS) -o mayorlongitud mayorlongitud.o String.o

todosiguales: todosiguales.o String.o
	$(CC) $(CFLAGS) -o todosiguales todosiguales.o String.o

suma: suma.o String.o
	$(CC) $(CFLAGS) -o suma suma.o String.o

%.o: %.c String.h
	$(CC) $(CFLAGS) -c $<

clean:
	-$(RM) *.o StringTest$(EXE) $(addsuffix $(EXE),$(PROGRAMS))
