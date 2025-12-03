CC = gcc
CFLAGS = -I include
SRC = src/main.c src/board.c src/game.c src/node.c
TARGET = twixt

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(SRC) $(CFLAGS) -o $(TARGET)

clean:
	rm -f $(TARGET) twixt.exe