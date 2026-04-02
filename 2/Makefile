all: format_output, calculator, arguments

flags =  -Wall -Wpedantic -Wextra
lint =  cpplint --linelength=120 --counting=detailed --filter=-build/include_what_you_use,-build/include_subdir,-runtime/arrays,-readability/casting

format_output_lint: format_output.c 
	$(lint) format_output.c

format_output: format_output.c
	gcc $(flags) format_output.c -o format_output.exe

calculator_lint:
	$(lint) calculator.c 

calculator: calculator.c
	gcc $(flags) calculator.c -o calculator.exe

arguments_lint:
	$(lint) arguments.c

arguments: arguments.c 
	gcc $(flags) arguments.c -o arguments.exe
