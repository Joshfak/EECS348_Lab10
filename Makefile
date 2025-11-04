CXX = g++
CXXFLAGS = -std=c++17 -Wall

all: main

main: main.o calculator.o
	$(CXX) $(CXXFLAGS) -o main main.o calculator.o

main.o: main.cpp calculator.h
	$(CXX) $(CXXFLAGS) -c main.cpp

calculator.o: calculator.cpp calculator.h
	$(CXX) $(CXXFLAGS) -c calculator.cpp

clean:
	rm -f *.o main