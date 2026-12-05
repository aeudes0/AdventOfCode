CC = gcc
# Strict embedded-friendly flags: C11 standard, all warnings enabled, treat warnings as errors
CFLAGS = -Wall -Wextra -Werror -Wno-error=unused-variable -Wno-error=unused-but-set-variable

# Default target if none specified
SRC ?= day1

# Compile only (produces day1.exe without running it)
build:
	$(CC) $(CFLAGS) $(SRC).c -o $(SRC).exe

# Compile and run
run: build
	./$(SRC).exe

# Remove all compiled binaries
clean:
	rm -f *.exe