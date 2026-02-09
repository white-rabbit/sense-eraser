CXX ?= c++
CXXFLAGS ?= -std=c++23 -Wall -Wextra -O2

all: sense_erasure

sense_erasure: main.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

clean:
	rm -f sense_erasure

