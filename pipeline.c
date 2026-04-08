#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int fd[2];

    if (pipe(fd) < 0) {
        perror("Error creando pipe");
        return 1;
    }

    // Hijo 1: ejecuta ls, escribe en pipe
    pid_t pid1 = fork();
    if (pid1 == 0) {
        close(fd[0]);
        dup2(fd[1], STDOUT_FILENO);  // stdout -> pipe[escritura]
        close(fd[1]);
        execlp("ls", "ls", NULL);
        perror("execlp ls");
        return 1;
    }

    // Hijo 2: ejecuta wc -l, lee del pipe
    pid_t pid2 = fork();
    if (pid2 == 0) {
        close(fd[1]);
        dup2(fd[0], STDIN_FILENO);   // stdin -> pipe[lectura]
        close(fd[0]);
        execlp("wc", "wc", "-l", NULL);
        perror("execlp wc");
        return 1;
    }

    // Padre: cierra pipe y espera
    close(fd[0]);
    close(fd[1]);
    wait(NULL);
    wait(NULL);

    return 0;
}
