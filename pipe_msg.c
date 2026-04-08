#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int fd[2];   // fd[0] = lectura, fd[1] = escritura

    if (pipe(fd) < 0) {
        perror("Error creando pipe");
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("Error en fork");
        return 1;
    }

    if (pid == 0) {
        // HIJO: lee del pipe
        close(fd[1]);   // cierra extremo de escritura

        char buffer[256];
        ssize_t n = read(fd[0], buffer, sizeof(buffer) - 1);
        buffer[n] = '\0';

        printf("Hijo recibe: %s\n", buffer);
        close(fd[0]);

    } else {
        // PADRE: escribe en el pipe
        close(fd[0]);   // cierra extremo de lectura

        const char *mensaje = "Hola hijo";
        printf("Padre envia: %s\n", mensaje);
        write(fd[1], mensaje, strlen(mensaje));
        close(fd[1]);

        wait(NULL);
    }

    return 0;
}
