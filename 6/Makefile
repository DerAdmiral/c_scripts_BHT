FLAGS = -Wall -Wextra -Wpedantic -std=c99
CC = gcc

lint:
	cpplint --linelength=120 --counting=detailed --filter=-build/include_what_you_use,-build/include_subdir,-runtime/arrays,-readability/casting --root=. *.c *.h


csv_read:
	$(CC) $(FLAGS) csv_read.c -o csv_read.exe

station_search:
	$(CC) $(FLAGS) csvtools.c csv_search -o station_search.exe

