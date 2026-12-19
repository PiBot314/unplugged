CC      = gcc
CFLAGS  = -Wall -Wextra -std=c11
TARGET  = unplugged

SRCS    = main.c album.c playlist.c song.c log.c
OBJS    = $(SRCS:.c=.o)
HDRS    = album.h playlist.h song.h log.h

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $(OBJS)

%.o: %.c $(HDRS)
	$(CC) $(CFLAGS) -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)
