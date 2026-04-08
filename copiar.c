#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Uso: %s <origen> <destino>\n", argv[0]);
        return 1;
    }

    int fd_origen = open(argv[1], O_RDONLY);
    if (fd_origen < 0) {
        perror("Error abriendo origen");
        return 1;
    }

    // O_WRONLY | O_CREAT | O_TRUNC: crear o sobreescribir
    int fd_destino = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd_destino < 0) {
        perror("Error abriendo destino");
        close(fd_origen);
        return 1;
    }

    char buffer[BUFFER_SIZE];
    ssize_t bytes_leidos;
    long total = 0;

    while ((bytes_leidos = read(fd_origen, buffer, BUFFER_SIZE)) > 0) {
        ssize_t bytes_escritos = write(fd_destino, buffer, bytes_leidos);
        if (bytes_escritos != bytes_leidos) {
            perror("Error escribiendo");
            break;
        }
        total += bytes_escritos;
    }

    close(fd_origen);
    close(fd_destino);

    printf("Copia completada: %ld bytes copiados.\n", total);
    return 0;
}
