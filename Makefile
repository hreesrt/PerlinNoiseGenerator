CXX = gcc
CXXFLAGS = -std=c23 -Wall 
SRC = ./main.c ./Vector2.c ./ExtraMath.c ./Random.c ./Utilities.c ./StringProcess.c
 
build: $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o ./main.exe