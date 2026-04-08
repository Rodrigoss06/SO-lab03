#include <stdio.h>
#include <unistd.h>

void leer_stat(pid_t *pid, long *utime, long *stime) {
    FILE *f = fopen("/proc/self/stat", "r");
    if (!f) return;

    // Campos del stat: pid (comm) estado ppid ... utime stime ...
    char comm[256], estado;
    int ppid;
    long dummy;

    fscanf(f, "%d %s %c %d", pid, comm, &estado, &ppid);
    // Saltar campos 5-13
    for (int i = 0; i < 9; i++) fscanf(f, "%ld", &dummy);
    fscanf(f, "%ld %ld", utime, stime);

    fclose(f);
}

long leer_memoria_kb() {
    FILE *f = fopen("/proc/self/status", "r");
    if (!f) return -1;

    char linea[256];
    long vmrss = -1;

    while (fgets(linea, sizeof(linea), f)) {
        if (sscanf(linea, "VmRSS: %ld", &vmrss) == 1)
            break;
    }

    fclose(f);
    return vmrss;
}

int main() {
    long ticks_por_segundo = sysconf(_SC_CLK_TCK);

    printf("Monitor de proceso (cada 5 segundos). Ctrl+C para salir.\n");
    printf("%-10s %-15s %-20s\n", "PID", "Memoria (KB)", "Tiempo CPU (s)");
    printf("--------------------------------------------------\n");

    while (1) {
        pid_t pid;
        long utime, stime;
        leer_stat(&pid, &utime, &stime);
        long memoria = leer_memoria_kb();
        double cpu_seg = (double)(utime + stime) / ticks_por_segundo;

        printf("%-10d %-15ld %-20.3f\n", pid, memoria, cpu_seg);
        fflush(stdout);
        sleep(5);
    }

    return 0;
}
