all:static shared

static:src/lib.cpp src/linkedlist.c
	mkdir -p build/objects
	mkdir -p build/lib/release
	g++ -c src/lib.cpp -o build/objects/lib.o -I include
	gcc -c src/linkedlist.c -o build/objects/linkedlist.o -I include
	ar rcs build/lib/release/libhashset.a build/objects/lib.o build/objects/linkedlist.o

shared:src/lib.cpp src/linkedlist.c
	mkdir -p build/objects
	mkdir -p build/lib/release
	g++ -fPIC -c src/lib.cpp -o build/objects/lib.o -I include
	gcc -c -fPIC src/linkedlist.c -o build/objects/linkedlist.o -I include
	g++ -shared build/objects/lib.o -o build/lib/release/libhashset.so build/objects/linkedlist.o

debug:src/lib.cpp src/linkedlist.c
	mkdir -p build/objects
	mkdir -p build/lib/debug
	g++ -g -c src/lib.cpp -o build/objects/lib.o -I include
	gcc -c -g -fPIC src/linkedlist.c -o build/objects/linkedlist.o -I include
	g++ -shared -g build/objects/lib.o build/objects/linkedlist.o -o build/lib/debug/libhashset.so

clean:
	rm -r build

install:
	sudo mv build/lib/debug/libhashset.so /usr/lib

test: test/test.cpp build/bin/test
	mkdir -p build/bin
	g++ -c test/test.cpp -o build/objects/test.o -I include
	g++ build/objects/test.o -o build/bin/test -Lbuild/lib/release -lhashset
	
	

main:all debug install test


