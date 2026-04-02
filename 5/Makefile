FLAGS= -Wall -Wextra -Wpedantic -std=c99
DEBUGG_FLAGS = $(FLAGS) -ggdb
CC = gcc

all: file_search file_copy file_cat file_tac file_head file_tail


lint:
	cpplint --linelength=120 --counting=detailed --filter=-build/include_what_you_use,-build/include_subdir,-runtime/arrays,-readability/casting --root=. *.c *.h

file_search:
	$(CC) $(FLAGS) file_search.c -o file_search.exe

file_search_dbg:
	$(CC) $(DEBUGG_FLAGS) file_search.c -o file_search.exe

file_copy:
	$(CC) $(FLAGS) file_copy.c -o file_copy.exe

file_cat:
	$(CC) $(FLAGS) file_cat.c -o file_cat.exe

file_tac:
	$(CC) $(FLAGS) file_tac.c -o file_tac.exe

file_tail:
	$(CC) $(FLAGS) file_tail.c -o file_tail.exe

file_head:
	$(CC) $(FLAGS) file_head.c -o file_head.exe