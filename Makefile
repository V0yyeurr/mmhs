CC  = g++
SRC = src/tokenizer.cpp
OBJ = bin/tokenizer.o
BIN = bin/tokenizer

run: $(BIN)
	./$(BIN)

$(BIN): $(OBJ)
	$(CC) $(OBJ) -o $(BIN) 

$(OBJ): $(SRC)
	$(CC) -g -c $(SRC) -o $(OBJ)

clear:
	rm $(OBJ) $(BIN)
