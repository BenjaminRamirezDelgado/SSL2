CC = gcc
TARGET = calc
SOURCES = main.c Parser.c Scanner.c

$(TARGET): $(SOURCES) Parser.h Scanner.h
	$(CC) $(SOURCES) -o $(TARGET)

clean:
	rm -f $(TARGET)
