#include <stdio.h>

#include "process.h"

void render_table(const ProcessList *list, int limit, char sort_mode)
{
    if (list == NULL) return;

    printf("\033[H\033[J");
    printf("\033[1;36m========== MONITOR DE PROCESOS LINUX ==========\033[0m\n\n");
    printf("Procesos detectados: \033[1m%zu\033[0m | Orden: %s | Actualizacion: 1 s\n\n",
           list->count, sort_mode == 'p' ? "PID" : "RAM");
    printf("\033[1;33m%-8s %-28s %-10s %12s\033[0m\n", "PID", "NOMBRE", "ESTADO", "RAM (MB)");
    puts("---------------------------------------------------------------------");

    if (limit < 0) limit = 0;
    size_t rows = (size_t)limit;
    if (rows > list->count) rows = list->count;

    for (size_t i = 0; i < rows; ++i) {
        const Process *p = &list->data[i];
        printf("%-8d %-28.28s %-10c %12.2f\n",
               p->pid, p->name, p->state, (double)p->memory_kb / 1024.0);
    }

    puts("---------------------------------------------------------------------");
    printf("\033[2m[m] Ordenar por RAM  [p] Ordenar por PID  [q] Salir\033[0m\n");
    fflush(stdout);
}
