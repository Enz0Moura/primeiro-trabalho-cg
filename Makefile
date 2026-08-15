CC = gcc
CFLAGS = -Wall -Wextra -std=c11
LIBS = -lglut -lGLU -lGL -lm

TARGET = geometrias

all:
	cd src && $(CC) $(CFLAGS) main.c geometry.c -o ../out/$(TARGET) $(LIBS)

run: all
	./out/$(TARGET)

clean:
	rm -f out/$(TARGET)

rebuild: clean all

.PHONY: all run clean rebuild