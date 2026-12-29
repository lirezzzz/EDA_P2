CXX      = g++
CXXFLAGS = -std=c++11 -O2 -Wall

p2: *.cpp *.h
	$(CXX) $(CXXFLAGS) -o p2 *.cpp

clean:
	rm -f p2

.PHONY: clean
