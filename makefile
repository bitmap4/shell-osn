CC = gcc
SRC = $(wildcard src/*.c)
EXEC = yotsh

# Build executable
$(EXEC): $(SRC)
	$(CC) -o $(EXEC) $(SRC)

clean:
	rm -f $(OBJ) $(EXEC)

run: $(EXEC)
	./$(EXEC)

debug:
	$(CC) -g -o $(EXEC) $(SRC)