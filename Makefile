CC=g++
CFLAGS= -Wall -c 
OBJ = ./obj
SRC = ./src
INC = ./include
BIN = ./bin
OBJS = $(OBJ)/main.o $(OBJ)/No_url.o $(OBJ)/No_host.o $(OBJ)/Fila.o $(OBJ)/Operacoes.o
HDRS = $(INC)/No_url.h $(INC)/No_host.h $(INC)/Fila.h $(INC)/Operacoes_string.h $(INC)/Msgassert.h
CFLAGS = -Wall -c -I$(INC)

EXE = $(BIN)/escalonador

all: $(EXE)

$(BIN)/escalonador : $(OBJS)
	$(CC) -o $(BIN)/escalonador $(OBJS) $(LIBS)

$(OBJ)/main.o: $(HDRS) $(SRC)/main.cpp
	$(CC) $(CFLAGS) -o $(OBJ)/main.o $(SRC)/main.cpp

$(OBJ)/Fila.o: $(HDRS) $(SRC)/Fila.cpp
	$(CC) $(CFLAGS) -o $(OBJ)/Fila.o $(SRC)/Fila.cpp

$(OBJ)/No_host.o: $(HDRS) $(SRC)/No_host.cpp
	$(CC) $(CFLAGS) -o $(OBJ)/No_host.o $(SRC)/No_host.cpp

$(OBJ)/No_url.o: $(HDRS) $(SRC)/No_url.cpp
	$(CC) $(CFLAGS) -o $(OBJ)/No_url.o $(SRC)/No_url.cpp

$(OBJ)/Operacoes.o: $(HDRS) $(SRC)/Operacoes.cpp
	$(CC) $(CFLAGS) -o $(OBJ)/Operacoes.o $(SRC)/Operacoes.cpp


clean:
	rm  $(EXE) $(OBJS)

# ./bin/escalonador <arquivoDeEntrada.txt>