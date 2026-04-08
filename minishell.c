#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_INPUT 1024
#define MAX_ARGS  64

int main() {
    char input[MAX_INPUT];
    char *args[MAX_ARGS];

    while (1) {
        printf("miShell> ");
        fflush(stdout);

        if (!fgets(input, MAX_INPUT, stdin))
            break;

        // Eliminar salto de linea
        input[strcspn(input, "\n")] = '\0';

        if (strlen(input) == 0)
            continue;

        if (strcmp(input, "exit") == 0) {
            printf("Saliendo de miShell...\n");
            break;
        }

        // Tokenizar entrada
        int i = 0;
        args[i] = strtok(input, " ");
        while (args[i] != NULL && i < MAX_ARGS - 1)
            args[++i] = strtok(NULL, " ");
        args[i] = NULL;

        pid_t pid = fork();

        if (pid < 0) {
            perror("Error en fork");
            continue;
        }

        if (pid == 0) {
            execvp(args[0], args);
            perror("Comando no encontrado");
            exit(1);
        } else {
            wait(NULL);
        }
    }

    return 0;
}
