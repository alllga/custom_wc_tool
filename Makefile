CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -Iinclude
LDFLAGS =
TEST_LDFLAGS = -lcmocka

SRC_DIR = src
OBJ_DIR = obj
BIN_DIR = bin
TEST_DIR = tests
INC_DIR = include

# Find all .c files in src except main.c for testing purposes
SOURCES = $(wildcard $(SRC_DIR)/*.c)
OBJECTS = $(patsubst $(SRC_DIR)/%.c, $(OBJ_DIR)/%.o, $(SOURCES))
NON_MAIN_OBJECTS = $(filter-out $(OBJ_DIR)/main.o, $(OBJECTS))

TEST_SOURCES = $(wildcard $(TEST_DIR)/*.c)
TEST_OBJECTS = $(patsubst $(TEST_DIR)/%.c, $(OBJ_DIR)/test_%.o, $(TEST_SOURCES))

TARGET = $(BIN_DIR)/custom_wc
TEST_TARGET = $(BIN_DIR)/test_runner

.PHONY: all clean test directories

all: directories $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_DIR)/test_%.o: $(TEST_DIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

test: directories $(TEST_TARGET)
	./$(TEST_TARGET)

$(TEST_TARGET): $(NON_MAIN_OBJECTS) $(TEST_OBJECTS)
	$(CC) $(CFLAGS) $(NON_MAIN_OBJECTS) $(TEST_OBJECTS) -o $(TEST_TARGET) $(LDFLAGS) $(TEST_LDFLAGS)

directories:
	@mkdir -p $(SRC_DIR) $(INC_DIR) $(TEST_DIR) $(OBJ_DIR) $(BIN_DIR)

clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)
