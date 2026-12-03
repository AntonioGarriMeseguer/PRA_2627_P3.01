CXXFLAGS = -std=c++17 -Wall -Wextra -g

main: main.cpp *.h
	g++ $(CXXFLAGS) -o main main.cpp

test: main
	./main

clean:
	rm -f main
