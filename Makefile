# make: main.c users.c strlib.c
# 	gcc -o main.c users.c strlib.c

SRC_DIR := src
OBJ_DIR := obj
BIN_DIR := bin

EXE: $(BIN_DIR)/banksystem

SRC := $(wildcard $(SRC_DIR)/*.c)

OBJ := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/*.o, $(SRC))

CC := gcc
CFLAGS := -I.

.PHONY: all clean dirs

all: dirs $(EXE)



# .SILENT:
# make: main.c users.c strlib.c
# 	$(CC) -o banksystem main.c users.c strlib.c files.c
# 	./banksystem
