# Makefile for Hello World Program

# Compiler
CXX = g++

# Compiler flags
CXXFLAGS = -std=c++23 -Wall

# Target executable
TARGET = json2nd

# Source files
SOURCES = src/main.cpp

# Build the target
all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES)

# Clean up build files
clean:
	rm -f $(TARGET)
