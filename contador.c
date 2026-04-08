#include <stdio.h>
#include <ctype.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s <archivo>\n", argv[0]);
        return 1;
    }

    FILE *f = fopen(argv[1], "r");
    if (!f) {
        perror("Error abriendo archivo");
        return 1;
    }

    int lineas = 0, palabras = 0, caracteres = 0;
    int dentro_palabra = 0;
    int c;

    while ((c = fgetc(f)) != EOF) {
        caracteres++;

        if (c == '\n')
            lineas++;

        if (isspace(c)) {
            dentro_palabra = 0;
        } else {
            if (!dentro_palabra) {
                palabras++;
                dentro_palabra = 1;
            }
        }
    }

    fclose(f);

    printf("Lineas    : %d\n", lineas);
    printf("Palabras  : %d\n", palabras);
    printf("Caracteres: %d\n", caracteres);

    return 0;
}
