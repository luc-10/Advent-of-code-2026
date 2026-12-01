SRC = main.cpp $(wildcard days/*.cpp)

run: $(SRC) days.hpp utils/readFiles.hpp
	g++ -Wall $(SRC) -o run