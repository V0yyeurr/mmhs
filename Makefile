CC  = g++
SRC = src/tokenizer.cpp
OBJ = bin/tokenizer.o
BIN = bin/tokenizer
DIR = bin

run: $(BIN)
	./$(BIN)

$(BIN): $(OBJ)
	$(CC) $(OBJ) -o $(BIN)

$(OBJ): $(SRC) | $(DIR)
	$(CC) -g -c $(SRC) -o $(OBJ)

$(DIR):
	mkdir -p $(DIR)

clear:
	rm -f $(OBJ) $(BIN)
