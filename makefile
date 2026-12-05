CXX = g++ 
CXXFLAGS = -std=c++17 -Wall -Wextra -g

.PHONY: all run clean 

all: a.out

a.out: main.cpp person.h
	$(CXX) $(CXXFLAGS) main.cpp -o a.out

run: a.out
	./a.out

clean: 
	rm -f a.out