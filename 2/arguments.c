// Copyright 2025 Andrin Azzola

#include <stdio.h>


int main(int unused_argc, char** argv) {
    (void)unused_argc;

    double a, b, res;
    char op;

    sscanf(argv[1], "%lf", &a);
    sscanf(argv[3], "%lf", &b);

    sscanf(argv[2], "%c", &op);


    switch (op) {
        case '+':
            res = a + b;
            break;
        case '-':
            res = a - b;
            break;
        case '*':
            res = a * b;
            break;
        case '/':
            if (b) {
                res = a / b;
                break;
            }
            __attribute__((fallthrough));
        default:
            res = 0.0;
    }

    printf("Das Ergebnis lautet: %+10.2lf\n", res);
    return 0;
}
