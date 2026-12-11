
CC = gcc
CFLAGS = -std=c99 -Wall -Wextra
LDFLAGS = -lOpenCL

TARGET = bitonic
SOURCES = bitonic.c milli.c CLutilities.c

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET) $(LDFLAGS)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
