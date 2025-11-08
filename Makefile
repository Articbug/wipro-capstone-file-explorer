# Makefile for File Explorer Project
CXX = g++
CXXFLAGS = -std=c++17 -Wall
TARGET = explorer
SRC = src/main.cpp

all:
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)
