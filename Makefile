CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -Iinclude

all: dsa_demo

dsa_demo: src/main.cpp include/*.h
	$(CXX) $(CXXFLAGS) -o dsa_demo src/main.cpp

dsa_tests: tests/tests.cpp include/*.h
	$(CXX) $(CXXFLAGS) -o dsa_tests tests/tests.cpp

test: dsa_tests
	./dsa_tests

run: dsa_demo
	./dsa_demo

clean:
	rm -f dsa_demo dsa_tests
