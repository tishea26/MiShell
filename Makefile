CC = gcc
CFLAGS = -Wall -Wextra -Iinclude
SRC_DIR = src
OBJ_DIR = build
TEST_DIR = test
SOURCES = $(wildcard $(SRC_DIR)/*.c)
SRC_LIB = $(filter-out $(SRC_DIR)/main.c, $(SOURCES))
OBJECTS_LIB = $(SRC_LIB:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
LIB = $(OBJ_DIR)/libmishell.a
TARGET = mishell
TEST_SOURCES = $(wildcard $(TEST_DIR)/*.c)
TEST_OBJECTS = $(TEST_SOURCES:$(TEST_DIR)/%.c=$(OBJ_DIR)/%.o)
TEST_EXECS = $(TEST_SOURCES:$(TEST_DIR)/%.c=$(OBJ_DIR)/%)

all: $(OBJ_DIR) $(LIB) $(TARGET)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(LIB): $(OBJECTS_LIB)
	ar rcs $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): $(OBJ_DIR)/main.o $(LIB)
	$(CC) $(CFLAGS) -o $@ $^

run: $(TARGET)
	./$(TARGET)

utest: $(OBJ_DIR) $(LIB) $(TEST_EXECS)
	$(foreach exec, $(TEST_EXECS), ./$(exec);)

ltest:
	gcc -o test_token_ch ./test/test_token_ch.c ./src/lexer.c ./src/parser.c -I ./include/ -Wall -Wextra
	./test_token_ch

$(OBJ_DIR)/%: $(OBJ_DIR)/%.o $(LIB) | $(OBJ_DIR)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -rf $(OBJ_DIR)

.PHONY: all run utest clean
