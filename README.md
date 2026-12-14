# SPE03_Durango_Luis — Planificacion de CPU (FCFS)

Implementacion en lenguaje C del algoritmo **First Come, First Served (FCFS)** para la asignatura **ITID452_Sistemas Operativos**.

## Compilacion
gcc -Wall -Wextra fcfs.c -o fcfs

## Ejecucion
./fcfs

Ingresa el numero de procesos (1 a 10) y luego cada proceso ordenado por tiempo de llegada (TL) en el formato: <Nombre> <TL> <R>.

## Validacion de casos de prueba
- Ejemplo modelo (Seccion 5.1): Gantt P1[0-7] P2[7-11] P3[11-12] P4[12-16] | TR = 8.75, TE = 4.75, TResp = 4.75.
- Ejemplo propio: Gantt P1[0-8] P2[8-10] P3[10-12] IDLE[12-14] P4[14-18] P5[18-21] | TR = 10.60, TE = 6.40, TResp = 6.40.
- Ejemplo comparativo comun (Seccion 5.2): Gantt P1[0-6] P2[6-8] P3[8-16] P4[16-19] P5[19-23] | TR = 11.00, TE = 6.40, TResp = 6.40.
