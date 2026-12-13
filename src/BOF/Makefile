BOFNAME := bof
CC_x64 := x86_64-w64-mingw32-gcc

all: clean x64 

x64:
	$(CC_x64) -I../Common -o ../../dist/$(BOFNAME).o -c main.c

clean:
	@ rm -f ../../dist/$(BOFNAME).o
