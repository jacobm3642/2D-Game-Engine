CC = clang
CFLAGS = -Wall -Werror -Wextra -mavx2 -msse2 -I./include -O3
DEFS = -DSCREEN_WIDTH=1280 -DSCREEN_HEIGHT=720 -DDEBUG -g
LIBS = -lSDL2 -lm -ltoml
SRC_DIR = src
OBJ_DIR = build/obj
BIN_DIR = build/bin
LIBS_DIR = libs

SRC = $(wildcard $(SRC_DIR)/*.c)
OBJ = $(SRC:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
LIB_OBJ = $(wildcard $(LIBS_DIR)/*.o)
EXEC = $(BIN_DIR)/main

.PHONY: all
all: $(EXEC)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(OBJ_DIR)
	bear -- $(CC) $(CFLAGS) $(DEFS) -c $< -o $@
	

copy-libs:
	@mkdir -p $(OBJ_DIR)
	@if [ -n "$(LIB_OBJ)" ]; then cp $(LIB_OBJ) $(OBJ_DIR)/; fi

$(EXEC): $(OBJ) copy-libs
	@mkdir -p $(BIN_DIR)
	$(CC) $(wildcard $(OBJ_DIR)/*.o) $(LIBS) -o $@

.PHONY: clean
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)
