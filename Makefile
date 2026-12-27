SOURCES:=$(wildcard src/*.cpp)
OBJECTS:=$(SOURCES:src/%.cpp=obj/%.o)

all : main 

main : $(OBJECTS) obj/main.o
	g++ -Iincludes $(OBJECTS) obj/main.o -o main

obj/main.o : main.cpp | obj
	g++ -Iincludes -c main.cpp -o obj/main.o

obj/%.o : src/%.cpp | obj
	g++ -Iincludes -c $< -o $@

obj :
	mkdir -p obj

clean :
	rm -f obj/*.o main

.PHONY : all clean
