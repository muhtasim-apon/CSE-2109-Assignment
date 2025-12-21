# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -O2

# Source files
SENDER_SRCS = sender.cpp bitvec.cpp crc16.cpp manchester.cpp error.cpp netutil.cpp
RECEIVER_SRCS = receiver.cpp bitvec.cpp crc16.cpp manchester.cpp netutil.cpp

# Executables
SENDER_BIN = sender
RECEIVER_BIN = receiver

# Default target
all: $(SENDER_BIN) $(RECEIVER_BIN)

# Build sender
$(SENDER_BIN): $(SENDER_SRCS)
	$(CXX) $(CXXFLAGS) $(SENDER_SRCS) -o $(SENDER_BIN)

# Build receiver
$(RECEIVER_BIN): $(RECEIVER_SRCS)
	$(CXX) $(CXXFLAGS) $(RECEIVER_SRCS) -o $(RECEIVER_BIN)

# Clean build
clean:
	rm -f $(SENDER_BIN) $(RECEIVER_BIN)

.PHONY: all clean
