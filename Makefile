CXX = g++
CXXFLAGS = -O2 -Wall -Wextra

all: main.exe

main.exe: main.cpp
	$(CXX) $(CXXFLAGS) main.cpp -o main.exe

run: main.exe
	./main.exe

test:
	python -m unittest discover tests

clean:
	@if exist main.exe del main.exe
