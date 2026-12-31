# Task 2.5: build mysh with one command

CXX = g++
CXXFLAGS = -g -Wall -Iinclude

# every .cpp in src/, and every .h in include/
SRCS = $(wildcard src/*.cpp)
HDRS = $(wildcard include/*.h)

# src/parser.cpp becomes build/parser.o
OBJS = $(SRCS:src/%.cpp=build/%.o)

# join all the object files into the program
mysh: $(OBJS)
	$(CXX) $(OBJS) -lreadline -o mysh

# compile one .cpp file into one .o file
build/%.o: src/%.cpp $(HDRS)
	mkdir -p build
	$(CXX) $(CXXFLAGS) -c $< -o $@

# delete everything that make created
clean:
	rm -rf build mysh

.PHONY: clean