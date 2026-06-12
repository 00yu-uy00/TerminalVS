CC = gcc
CFLAGS = -Wall -Wextra -02
LIBS = -lncurses

TARGET = survivor

all: $(TARGET)

$(TARTGET): $(SRCS)
		$(CC) $(CFLAGS) $(SRCS) -o $(TARGET) $(LIBS)

clean:
		rm -f $(TARGET)