// Copyright 2025 Andrin Azzola

#include <stdio.h>
#include <stdint.h>

typedef double vec3[3];


int32_t read_vector_with_prompt(char* prompt, vec3 vec) {
    // prints the given prompt and reads in a vector
    printf("%s", prompt);
    return scanf("%lf,%lf,%lf", &vec[0], &vec[1], &vec[2]);
}

void cross_product(vec3 a, vec3 b, vec3 res) {
    // the crossproduct according to wikipedia: https://en.wikipedia.org/wiki/Cross_product
    res[0] = a[1]*b[2]-a[2]*b[1];
    res[1] = a[2]*b[0]-a[0]*b[2];
    res[2] = a[0]*b[1]-a[1]*b[0];
}

int main(void) {
    vec3 a, b, c;

    read_vector_with_prompt("Erster Vektor (x,y,z): ", a);
    read_vector_with_prompt("Zweiter Vektor (x,y,z): ", b);

    cross_product(a, b, c);

    printf("Das Kreuzprodukt lautet:\nX=%+10.2lf\nY=%+10.2lf\nZ=%+10.2lf\n", c[0], c[1], c[2]);

    return 0;
}
