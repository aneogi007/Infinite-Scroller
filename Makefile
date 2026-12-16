sources = $(wildcard src/*.cpp) src/gl_core_3_3.c
libs = -lGL -lglut -ldl
outname = base_freeglut

all:
	g++ -std=c++17 -O2 -Iinclude $(sources) $(libs) -o $(outname)
clean:
	rm -f $(outname)
