FLAGS = -Wextra -Wpedantic -Wall -Werror -std=c99

palindrome:
	gcc $(FLAGS) palindrome.c -o palindrome.exe

string_tools:
	gcc $(FLAGS) string_tools.c string_tools_main.c -o string_tools_main

gdi_sort:
	gcc $(FLAGS) gdi_sort.c -o gdi_sort.exe

lint:
	cpplint --linelength=120 --counting=detailed --filter=-build/include_what_you_use,-build/include_subdir,-runtime/arrays,-readability/casting --root=. palindrome.c string_tools.c string_tools.h gdi_sort.c