#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Uso: %s <comando> [args...]\n", argv[0]);
        return 1;
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("Error en fork");
        return 1;
    }

    if (pid == 0) {
        // Proceso hijo: ejecuta el comando
        // argv+1 apunta al comando y sus argumentos
        execvp(argv[1], argv + 1);
        // Si execvp retorna, hubo error
        perror("Error en execvp");
        exit(1);
    } else {
        // Proceso padre: espera al hijo
        int estado;
        wait(&estado);

        if (WIFEXITED(estado))
            printf("[Padre] Comando terminado con codigo: %d\n", WEXITSTATUS(estado));
    }

    return 0;
}
