
TARGET = program.exe

.PHONY: all clean

all: $(TARGET)

main.o: main.c stack.h file.h merge_sort.h direct_insertion_sort.h
	gcc -c main.c -o main.o

stack.o: stack.c stack.h
	gcc -c stack.c -o stack.o

file.o: file.c file.h stack.h
	gcc -c file.c -o file.o

merge_sort.o: merge_sort.c merge_sort.h stack.h
	gcc -c merge_sort.c -o merge_sort.o

direct_insertion_sort.o: direct_insertion_sort.c direct_insertion_sort.h stack.h
	gcc -c direct_insertion_sort.c -o direct_insertion_sort.o

$(TARGET): main.o stack.o file.o merge_sort.o direct_insertion_sort.o
	gcc -o $(TARGET) main.o stack.o file.o merge_sort.o direct_insertion_sort.o

clean:
	del /Q *.o $(TARGET) 2>NUL
