#include <stdio.h>
#include <string.h>

#define MAX_PROCESOS 10
#define MAX_NOMBRE 16

int main(void) {
    int n;
    char proceso[MAX_PROCESOS][MAX_NOMBRE];
    int llegada[MAX_PROCESOS];
    int rafaga[MAX_PROCESOS];
    int inicio[MAX_PROCESOS];
    int fin[MAX_PROCESOS];
    int retorno[MAX_PROCESOS];
    int espera[MAX_PROCESOS];
    int respuesta[MAX_PROCESOS];

    printf("====================================================\n");
    printf("   PLANIFICACION DE CPU - ALGORITMO FCFS            \n");
    printf("====================================================\n");
    printf("Ingrese el numero de procesos (1 a %d): ", MAX_PROCESOS);

    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_PROCESOS) {
        fprintf(stderr, "Error: el numero de procesos debe estar entre 1 y %d.\n", MAX_PROCESOS);
        return 1;
    }

    printf("\nIngrese los procesos ordenados por tiempo de llegada (TL):\n");
    for (int i = 0; i < n; i++) {
        printf("Proceso %d - Nombre, Llegada (TL) y Rafaga (R) [ej. P%d 0 5]: ", i + 1, i + 1);
        if (scanf("%15s %d %d", proceso[i], &llegada[i], &rafaga[i]) != 3) {
            fprintf(stderr, "Error: formato de entrada invalido en el proceso %d.\n", i + 1);
            return 1;
        }
        if (llegada[i] < 0 || rafaga[i] <= 0) {
            fprintf(stderr, "Error: TL debe ser >= 0 y R debe ser > 0.\n");
            return 1;
        }
        if (i > 0 && llegada[i] < llegada[i - 1]) {
            fprintf(stderr, "Error: los procesos deben ingresarse ordenados por llegada (TL).\n");
            return 1;
        }
    }

    int tiempo = 0;
    double suma_retorno = 0.0;
    double suma_espera = 0.0;
    double suma_respuesta = 0.0;

    for (int i = 0; i < n; i++) {
        if (tiempo < llegada[i]) {
            tiempo = llegada[i];
        }

        inicio[i] = tiempo;
        fin[i] = inicio[i] + rafaga[i];
        tiempo = fin[i];

        retorno[i] = fin[i] - llegada[i];
        espera[i] = retorno[i] - rafaga[i];
        respuesta[i] = inicio[i] - llegada[i];

        suma_retorno += retorno[i];
        suma_espera += espera[i];
        suma_respuesta += respuesta[i];
    }

    printf("\nDiagrama de Gantt:\n");
    tiempo = 0;
    for (int i = 0; i < n; i++) {
        if (tiempo < llegada[i]) {
            printf("IDLE[%d-%d] ", tiempo, llegada[i]);
        }
        printf("%s[%d-%d]", proceso[i], inicio[i], fin[i]);
        if (i < n - 1) {
            printf(" ");
        }
        tiempo = fin[i];
    }
    printf("\n");

    printf("\n--------------------------------------------------------------------\n");
    printf("%-8s %6s %6s %6s %8s %8s %10s\n",
           "Proceso", "TL", "R", "TF", "TR", "TE", "TResp");
    printf("--------------------------------------------------------------------\n");

    for (int i = 0; i < n; i++) {
        printf("%-8s %6d %6d %6d %8d %8d %10d\n",
               proceso[i],
               llegada[i],
               rafaga[i],
               fin[i],
               retorno[i],
               espera[i],
               respuesta[i]);
    }

    printf("--------------------------------------------------------------------\n");
    printf("Promedios:                      TR = %.2f | TE = %.2f | TResp = %.2f\n",
           suma_retorno / n,
           suma_espera / n,
           suma_respuesta / n);
    printf("--------------------------------------------------------------------\n");

    return 0;
}
