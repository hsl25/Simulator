#
#         File: makefile
#       Author: Steve Gunn
#      License: MIT License
#         Date: 27th October 2018
#  Description: Makefile to build circuit simulator.
#

# CC = g++
# FLAGS = -pedantic -Wall

# main: main.o vector.o matrix.o
# 	$(CC) main.o vector.o matrix.o -o main.exe $(FLAGS)

# main.o: main.cpp
# 	$(CC) -o main.o -c main.cpp $(FLAGS)

# analyse: analyse.cpp circuit.o matrix.o vector.o 
# 	$(CC) analyse.cpp circuit.o matrix.o vector.o -o analyse.exe $(FLAGS)

# circuit.o: circuit.cpp circuit.hpp
# 	$(CC) -o circuit.o -c circuit.cpp $(FLAGS)

# matrix.o: matrix.cpp matrix.hpp
# 	$(CC) -o matrix.o -c matrix.cpp $(FLAGS)

# vector.o: vector.cpp vector.hpp
# 	$(CC) -o vector.o -c vector.cpp $(FLAGS)

# run:
# 	make analyse --silent
# 	analyse.exe

# clean:
# 	del /F *.o analyse.exe
	
# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -std=c++11

# Target executable name
TARGET = main

# Source files
SOURCES = main.cpp simulator.cpp circuit.cpp fourier.cpp logic_ga.cpp matrix.cpp vector.cpp

# Object files (automatically generated from SOURCES)
OBJECTS = $(SOURCES:.cpp=.o)

# Header files (for dependency tracking)
HEADERS = vector.hpp matrix.hpp circuit.hpp fourier.hpp logic_ga.hpp simulator.hpp

# Default target - builds the executable
all: $(TARGET)

# Link object files to create the executable
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

# Compile source files into object files
%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Clean up generated files
clean:
	rm -f $(OBJECTS) $(TARGET)

# Run the program
run: $(TARGET)
	./$(TARGET)

# Phony targets (not actual files)
.PHONY: all clean run
