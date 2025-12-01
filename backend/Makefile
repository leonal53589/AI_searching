# Makefile for AI Search Engine Backend

# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -std=c++11 -Wall -O2 -pthread

# Debug flags
DEBUGFLAGS = -std=c++11 -Wall -g -pthread

# Libraries
LIBS = -lcurl

# Target executable
TARGET = server

# Source files
SOURCES = server.cpp

# Default target
all: $(TARGET)

# Build the server
$(TARGET): $(SOURCES)
	@echo "Compiling AI Search Engine backend..."
	$(CXX) $(CXXFLAGS) $(SOURCES) -o $(TARGET) $(LIBS)
	@echo "Build successful! Run with: ./$(TARGET)"

# Debug build
debug: $(SOURCES)
	@echo "Compiling in debug mode..."
	$(CXX) $(DEBUGFLAGS) $(SOURCES) -o $(TARGET) $(LIBS)
	@echo "Debug build complete!"

# Clean build artifacts
clean:
	@echo "Cleaning build files..."
	rm -f $(TARGET)
	@echo "Clean complete!"

# Run the server
run: $(TARGET)
	@echo "Starting server..."
	./$(TARGET)

# Install dependencies (Ubuntu/Debian)
install-deps:
	@echo "Installing dependencies..."
	sudo apt-get update
	sudo apt-get install -y build-essential libcurl4-openssl-dev
	@echo "Dependencies installed!"

# Check if dependencies are installed
check-deps:
	@echo "Checking dependencies..."
	@which g++ > /dev/null || (echo "g++ not found!" && exit 1)
	@pkg-config --exists libcurl || (echo "libcurl not found!" && exit 1)
	@echo "All dependencies are installed!"

.PHONY: all debug clean run install-deps check-deps
