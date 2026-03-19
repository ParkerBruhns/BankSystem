# ─── Directory Layout ───────────────────────────────────────────────
SRC_DIR := src
OBJ_DIR := obj
BIN_DIR := bin
INCLUDE_DIR := include

# ─── Output Binary ──────────────────────────────────────────────────
TARGET := $(BIN_DIR)/banksystem

# ─── Auto-discover ALL .c files in src/ ─────────────────────────────
# $(wildcard pattern) expands to every file matching the pattern.
# So SRC will be something like: src/main.c src/users.c src/strlib.c ...
SRC := $(wildcard $(SRC_DIR)/*.c)

# ─── Derive object file paths from source file paths ────────────────
# $(patsubst from-pattern, to-pattern, text) does pattern substitution.
# This turns  src/foo.c  →  obj/foo.o  for every file in SRC.
OBJ := $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SRC))

# ─── Compiler Settings ──────────────────────────────────────────────
CC      := gcc
# -Wall turns on all common warnings. Always use this while learning!
# -Wextra turns on extra warnings beyond -Wall.
# -g adds debug info so tools like gdb and valgrind work properly.
# -I$(SRC_DIR) tells gcc to look in src/ when resolving #include "..."
CFLAGS  := -Wall -Wextra -g -I$(SRC_DIR)

# ─── Default target ─────────────────────────────────────────────────
# 'all' is the first target, so running plain `make` builds everything.
.PHONY: all clean dirs

all: dirs $(TARGET)

# ─── Link step ──────────────────────────────────────────────────────
# This rule says: to build the binary, you need all the .o files.
# $@ = the target (bin/banksystem)
# $^ = all prerequisites (every .o file)
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

# ─── Compile step (pattern rule) ────────────────────────────────────
# This single rule handles EVERY .c → .o compilation automatically.
# Make will use it for src/main.c→obj/main.o, src/users.c→obj/users.o, etc.
# $< = the first prerequisite (the .c file)
# $@ = the target (the .o file)
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(INCLUDE_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# ─── Create directories if they don't exist ─────────────────────────
# The | in a prerequisite list means "order-only" — make sure these
# exist before building, but don't rebuild if they change.
dirs:
	mkdir -p $(OBJ_DIR) $(BIN_DIR) $(INCLUDE_DIR)

# ─── Clean up all build artifacts ───────────────────────────────────
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)
