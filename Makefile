CC = gcc
CFLAGS = -Wall -Wextra -Iinclude -g -fsanitize=address
SRC_DIR = src
OBJ_DIR = build
TEST_DIR = test
SOURCES = $(wildcard $(SRC_DIR)/*.c)
SRC_LIB = $(filter-out $(SRC_DIR)/main.c, $(SOURCES))
OBJECTS_LIB = $(SRC_LIB:$(SRC_DIR)/%.c=$(OBJ_DIR)/%.o)
LIB = $(OBJ_DIR)/libmishell.a
TARGET = mishell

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

utest: $(OBJ_DIR) $(LIB)
	@for test_file in $(wildcard $(TEST_DIR)/*.c); do \
		test_name=$$(basename $$test_file .c); \
		$(CC) $(CFLAGS) -o $(OBJ_DIR)/$$test_name $$test_file $(LIB); \
		./$(OBJ_DIR)/$$test_name; \
	done

clean:
	rm -rf $(OBJ_DIR) $(TARGET)

.PHONY: all run utest clean
