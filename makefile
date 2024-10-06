CC = gcc
SRC = $(wildcard src/*.c) $(wildcard src/shell/*.c)
EXEC = yotsh
CFLAGS = -lreadline -lcurl
DBGFLAGS = -g -O0 -Wall -Wextra

$(EXEC): $(SRC)
	$(CC) -o $(EXEC) $(SRC) $(CFLAGS)

clean:
	rm -f $(OBJ) $(EXEC) yotsh.log

run: $(EXEC)
	./$(EXEC)

debug:
	$(CC) -o $(EXEC) $(SRC) $(CFLAGS) $(DBGFLAGS)

install:
	cp $(EXEC) /usr/local/bin