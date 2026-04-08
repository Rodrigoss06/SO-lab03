#include <stdio.h>
#include <string.h>

int contar_ocurrencias(const char *linea, const char *palabra) {
    int count = 0;
    const char *ptr = linea;
    size_t len = strlen(palabra);

    while ((ptr = strstr(ptr, palabra)) != NULL) {
        count++;
        ptr += len;
    }
    return count;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Uso: %s <palabra> <archivo>\n", argv[0]);
        return 1;
    }

    const char *palabra  = argv[1];
    const char *archivo  = argv[2];

    FILE *f = fopen(archivo, "r");
    if (!f) {
        perror("Error abriendo archivo");
        return 1;
    }

    char linea[4096];
    int num_linea = 0;
    int total = 0;

    while (fgets(linea, sizeof(linea), f)) {
        num_linea++;
        int ocurrencias = contar_ocurrencias(linea, palabra);
        if (ocurrencias > 0) {
            // Quitar salto de linea para impresion limpia
            linea[strcspn(linea, "\n")] = '\0';
            printf("[Linea %3d | x%d] %s\n", num_linea, ocurrencias, linea);
            total += ocurrencias;
        }
    }

    fclose(f);
    printf("\n\"%s\" aparece %d veces en total.\n", palabra, total);
    return 0;
}
