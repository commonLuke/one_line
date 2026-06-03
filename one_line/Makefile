CC = gcc
CFLAGS = $(shell pkg-config --cflags raylib)
LIBS = $(shell pkg-config --libs raylib) -framework CoreVideo -framework IOKit -framework Cocoa -framework GLUT -framework OpenGL

one_line: one_line.c
	$(CC) one_line.c -o one_line $(CFLAGS) $(LIBS)

clean:
	rm -f one_line
