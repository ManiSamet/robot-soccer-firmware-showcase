# Compiler
CC = clang

# Flags
CFLAGS = -I. -I/opt/homebrew/include -Wall -Wextra

# Linker flags
LDFLAGS = -L/opt/homebrew/lib -lcunit

# Output executable name
TARGET = mock_main

# Source files
SRCS = mock_main.c mock_motors.c

# Object files
OBJS = $(SRCS:.c=.o)

# Default target
all: $(TARGET)

# Rule to build the target
$(TARGET): $(OBJS)
	$(CC) -o $@ $^ $(LDFLAGS)

# Rule to compile source files to object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean up build files
clean:
	rm -f $(OBJS) $(TARGET)
