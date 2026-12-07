#include <stdio.h>
#include <stdlib.h>

int main() {

    int xpos = 1;

    char *string = malloc(50);
    for (int i = 65; i < 115; i++) {
        string[i - 65] = (char) i;
    }

    printf("%s\n", string);

    string = realloc(string, 51);
    string[50] = 's';
    printf("%s\n", string);

    for (int i = 50; i >= 1; i--) {
        string[i] = string[i - 1];
    }

    printf("%s\n", string);
    return 0;
}