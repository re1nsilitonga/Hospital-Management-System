# Compiler and flags
CC = gcc
CFLAGS = -g -Wall -I../src/header

# Paths
SRC_DIR = ../src/c
HEADER_DIR = ../src/header
BUILD_DIR = build
SRCS = main.c $(wildcard c/*.c)
HEADERS = $(wildcard $(HEADER_DIR)/*.h)
OBJS = $(SRCS:.c=.o)

# Target binary
TARGET = main

# Default target
all: $(TARGET)

# Link object files into executable
$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $(TARGET)

# Compile each .c file into .o
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c $(HEADERS)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build
clean:
	rm -rf $(BUILD_DIR)
	rm -f $(TARGET)
