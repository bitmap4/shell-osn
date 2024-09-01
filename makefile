# comeile src/*.c

# Compiler
CC = gcc


# Source files
SRC = $(wildcard src/*.c)

# Executable
EXEC = yotsh

# Build executable
# no object files of cflags
$(EXEC): $(SRC)
	$(CC) -o $(EXEC) $(SRC)

# Build object files
%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

# Clean
clean:
	rm -f $(OBJ) $(EXEC)

# Run
run: $(EXEC)
	./$(EXEC)