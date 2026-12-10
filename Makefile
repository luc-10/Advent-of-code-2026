SRC = $(wildcard *.cpp days/*.cpp)
OBJ = $(SRC:%.cpp=build/%.o)

run: $(OBJ)
	g++ -std=c++20 $(OBJ) -o run -lz3

build/%.o: %.cpp days.hpp utils/readFiles.hpp
	@mkdir -p $(dir $@)
	g++ -std=c++20 -Wall -O2 -c $< -o $@

clean:
	rm -rf build run