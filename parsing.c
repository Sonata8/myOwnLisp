#include <stdio.h>

static char input[2048];

int main(int atgc, char** argv) {

    puts("Lispy Version 11.4.51.4");
    puts("Press Ctrl+c to Exit\n");

    while (1) {
        fputs("lispy>", stdout);

        fgets(input, 2048, stdin);

        printf("No you're a %s", input);
    }

    return 0;
}