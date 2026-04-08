#include <stdio.h>
#include <math.h>

#define MAX_ITER 100
#define TOLERANCIA 1e-10

// Calcula raiz n-esima de 'a' usando Newton-Raphson
// f(x) = x^n - a  =>  f'(x) = n * x^(n-1)
double newton_raphson(double a, int n, double x0) {
    double x_prev, x_curr = x0;
    double error_abs, error_rel;
    int iter = 0;

    printf("\n%-5s %-20s %-20s %-20s\n", "Iter", "x", "Error Abs", "Error Rel");
    printf("----------------------------------------------------------------------\n");

    do {
        x_prev = x_curr;
        // x(n+1) = x(n) - f(x)/f'(x)
        double fx  = pow(x_prev, n) - a;
        double dfx = n * pow(x_prev, n - 1);

        if (fabs(dfx) < 1e-15) {
            printf("Derivada cercana a cero. Abortando.\n");
            return x_curr;
        }

        x_curr = x_prev - fx / dfx;

        error_abs = fabs(x_curr - x_prev);
        error_rel = (fabs(x_curr) > 1e-15) ? error_abs / fabs(x_curr) : error_abs;

        printf("%-5d %-20.15f %-20.2e %-20.2e\n", iter, x_curr, error_abs, error_rel);
        iter++;

    } while (error_abs > TOLERANCIA && iter < MAX_ITER);

    if (iter >= MAX_ITER)
        printf("Advertencia: se alcanzo el maximo de iteraciones (%d).\n", MAX_ITER);
    else
        printf("Convergencia en %d iteraciones.\n", iter);

    return x_curr;
}

int main() {
    double numero;
    int opcion;

    printf("=== Metodo de Newton-Raphson ===\n");
    printf("Ingrese el numero: ");
    scanf("%lf", &numero);

    printf("Tipo de raiz:\n");
    printf("  1. Cuadrada (sqrt)\n");
    printf("  2. Cubica\n");
    printf("  3. Quinta\n");
    printf("Opcion: ");
    scanf("%d", &opcion);

    int n;
    char *nombre;
    switch (opcion) {
        case 1: n = 2; nombre = "cuadrada"; break;
        case 2: n = 3; nombre = "cubica";   break;
        case 3: n = 5; nombre = "quinta";   break;
        default:
            printf("Opcion invalida.\n");
            return 1;
    }

    double x0 = (numero > 0) ? numero / n : -1.0;  // estimacion inicial
    printf("\nBuscando raiz %s de %.4f (x0 = %.4f)...", nombre, numero, x0);

    double resultado = newton_raphson(numero, n, x0);

    printf("\nResultado : %.15f\n", resultado);
    printf("Verificacion: %.15f^%d = %.15f\n", resultado, n, pow(resultado, n));

    return 0;
}
