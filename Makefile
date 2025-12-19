CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2
LDFLAGS = 

# Source files
CRC_SRC = crc16.c
MANCHESTER_SRC = manchester.c
ERROR_INJECT_SRC = error_inject.c
SENDER_SRC = sender.c
RECEIVER_SRC = receiver.c

# Object files
CRC_OBJ = $(CRC_SRC:.c=.o)
MANCHESTER_OBJ = $(MANCHESTER_SRC:.c=.o)
ERROR_INJECT_OBJ = $(ERROR_INJECT_SRC:.c=.o)
SENDER_OBJ = $(SENDER_SRC:.c=.o)
RECEIVER_OBJ = $(RECEIVER_SRC:.c=.o)

# Executables
SENDER_EXEC = sender
RECEIVER_EXEC = receiver

# Default target
all: $(SENDER_EXEC) $(RECEIVER_EXEC)

# Build sender
$(SENDER_EXEC): $(SENDER_OBJ) $(CRC_OBJ) $(MANCHESTER_OBJ) $(ERROR_INJECT_OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Build receiver
$(RECEIVER_EXEC): $(RECEIVER_OBJ) $(CRC_OBJ) $(MANCHESTER_OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Compile object files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean build artifacts
clean:
	rm -f $(SENDER_EXEC) $(RECEIVER_EXEC) *.o

# Run receiver
run-receiver: $(RECEIVER_EXEC)
	./$(RECEIVER_EXEC)

# Run sender (example)
run-sender: $(SENDER_EXEC)
	./$(SENDER_EXEC) "Hello World"

# Build and run complete test
run: $(SENDER_EXEC) $(RECEIVER_EXEC)
	@echo "========================================="
	@echo "Starting CRC-16 Communication Test"
	@echo "========================================="
	@echo "Starting receiver in background..."
	@./$(RECEIVER_EXEC) & echo $$! > .receiver.pid
	@sleep 1
	@echo "Sending test messages..."
	@echo ""
	@./$(SENDER_EXEC) "Hello World"
	@sleep 1
	@echo ""
	@./$(SENDER_EXEC) "Testing CRC-16 with Manchester encoding!"
	@sleep 1
	@echo ""
	@echo "========================================="
	@echo "Stopping receiver..."
	@kill `cat .receiver.pid` 2>/dev/null || true
	@rm -f .receiver.pid
	@echo "Test complete!"
	@echo "========================================="

# Help
help:
	@echo "Available targets:"
	@echo "  all           - Build both sender and receiver (default)"
	@echo "  sender        - Build sender only"
	@echo "  receiver      - Build receiver only"
	@echo "  clean         - Remove all build artifacts"
	@echo "  run           - Build and run complete test with sender/receiver"
	@echo "  run-receiver  - Build and run receiver"
	@echo "  run-sender    - Build and run sender with example message"
	@echo "  help          - Show this help message"

.PHONY: all clean run run-receiver run-sender help