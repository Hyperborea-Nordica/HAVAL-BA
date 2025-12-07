CC=gcc
CFLAGS=-O2 -Wall

SRC=haval.c haval_cli.c
BIN=haval

all: $(BIN)

$(BIN): $(SRC)
	$(CC) $(CFLAGS) -o $@ $(SRC)

clean:
	rm -f $(BIN) *.o

.PHONY: all clean

