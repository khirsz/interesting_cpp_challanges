CXX = g++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra -pedantic
SRC = main.cpp
TARGET = main

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) -o $@ $^

clean:
	rm -f $(TARGET) *.o