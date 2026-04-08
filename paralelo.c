#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <time.h>

#define N         1000000
#define PROCESOS  4

int main() {
    srand(time(NULL));

    // Generar arreglo
    int *arr = malloc(N * sizeof(int));
    if (!arr) { perror("malloc"); return 1; }

    for (int i = 0; i < N; i++)
        arr[i] = rand() % 100;   // valores 0-99

    int segmento = N / PROCESOS;
    int pipes[PROCESOS][2];

    // Crear pipes y forks
    for (int p = 0; p < PROCESOS; p++) {
        if (pipe(pipes[p]) < 0) { perror("pipe"); return 1; }

        pid_t pid = fork();

        if (pid < 0) { perror("fork"); return 1; }

        if (pid == 0) {
            // HIJO: calcular suma parcial
            close(pipes[p][0]);   // no necesita leer

            int inicio = p * segmento;
            int fin    = (p == PROCESOS - 1) ? N : inicio + segmento;

            long suma = 0;
            for (int i = inicio; i < fin; i++)
                suma += arr[i];

            write(pipes[p][1], &suma, sizeof(long));
            close(pipes[p][1]);

            free(arr);
            exit(0);
        }

        // Padre cierra extremo de escritura de este pipe
        close(pipes[p][1]);
    }

    // PADRE: recopilar sumas
    long suma_total = 0;
    for (int p = 0; p < PROCESOS; p++) {
        long suma_parcial;
        read(pipes[p][0], &suma_parcial, sizeof(long));
        close(pipes[p][0]);
        printf("Proceso %d: suma parcial = %ld\n", p, suma_parcial);
        suma_total += suma_parcial;
    }

    // Esperar a todos los hijos
    for (int p = 0; p < PROCESOS; p++)
        wait(NULL);

    printf("\nSuma total = %ld\n", suma_total);

    free(arr);
    return 0;
}
