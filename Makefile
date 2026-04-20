SOURCES:=$(wildcard src/*.cpp)
OBJECTS:=$(SOURCES:src/%.cpp=obj/%.o)

all : main 

main : $(OBJECTS) obj/main.o
	g++ -Iincludes $(OBJECTS) obj/main.o -o main

obj/main.o : main.cpp
	g++ -Iincludes -c main.cpp -o obj/main.o

obj/%.o : src/%.cpp
	g++ -Iincludes -c $< -o $@

clean :
	rm -f obj/*.o main

.PHONY : all clean 
