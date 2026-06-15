CC = gcc
CFLAGS = -Wall -Wextra -O2
LIBS = -lncurses -lm

TARGET = survivor

SRCS = main.c render.c game.c

all: $(TARGET)

$(TARGET): $(SRCS)
		$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) $(LIBS)

clean:
		rm -f $(TARGET)