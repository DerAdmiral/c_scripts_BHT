#include <stdint.h>
#include <stdio.h>

#define SIZE 256

char buffer[256];

int main(int argc, char** argv) {
    uint64_t number;
    char* __throwaway = fgets(buffer, SIZE, stdin);
    int res = sscanf(buffer, "%lu", &number);
    
    for (int i = 0; buffer[i]; i++) {
        printf("'%d'", buffer[i]);
    }
    
    printf("Input: %lu, res: %d", number, res);
    return 0;
}
