// Copyright 2025 Andrin Azzola

#include <stdio.h>

extern int errno;

double do_div(double a, double b) {
    if (b) {
        return a/b;
    }
    return 0.0f;
}

int main(void) {
    double a, b, res;
    char op;

    printf("Gib deine Rechenaufgabe ein: ");
    scanf("%lf %c %lf", &a, &op, &b);

    // Thise code gore is not my fault -_-,
    // I'd rather use switch case, but who am I to critizise

    res = op == '+' ? a+b : (op == '-' ? a-b : (op == '*' ? a*b : do_div(a, b)));

    printf("Das Ergebnis lautet: %.2lf", res);

    return 0;
}
