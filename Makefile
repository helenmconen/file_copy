CC = gcc

CFLAGS = -Wall

# name of exc file
TARGET = my_copy

# make
all: $(TARGET)

$(TARGET): my_copy.c
	$(CC) $(CFLAGS) -o $(TARGET) my_copy.c

# clean:
clean:
	rm -f $(TARGET)