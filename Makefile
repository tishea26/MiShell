CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -g -fsanitize=address
SRC_DIR = src
OBJ_DIR = obj
TEST_DIR = tests
SOURCES = $(wildcard $(SRC_DIR)/*.c)
SRC_LIB = $(filter-out $(SRC_DIR)/main.c, $(SOURCES))
OBJECTS_LIB = $(SRC_LIB:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
LIB = $(OBJ_DIR)/libmishell.a
TARGET = mishell
TEST_SOURCES = $(wildcard $(TEST_DIR)/*.c)
TEST_OBJECTS = $(TEST_SOURCES:$(TEST_DIR)/%.c=$(OBJ_DIR)/%.o)
TEST_EXECS = $(TEST_SOURCES:$(TEST_DIR)/%.c=$(OBJ_DIR)/%)

build: $(OBJ_DIR) $(LIB) $(TARGET)

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

$(LIB): $(OBJECTS_LIB)
	ar rcs $@ $^

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/%.o: $(TEST_DIR)/%.c | $(OBJ_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): $(OBJ_DIR)/main.o $(LIB)
	$(CC) $(CFLAGS) -o $@ $^

run: $(TARGET)
	./$(TARGET)

utest: $(OBJ_DIR) $(LIB) $(TEST_EXECS)
	$(foreach exec, $(TEST_EXECS), ./$(exec);)

$(OBJ_DIR)/%: $(OBJ_DIR)/%.o $(LIB) | $(OBJ_DIR)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -rf $(OBJ_DIR)

.PHONY: build run utest clean
