#include <stdio.h>
#include "process.h"

void render_table(const ProcessList *list, int limit){
  printf("\033[H\033[J");

  printf("\033[1;36m=== MONITOR DE PROCESOS LINUX ===\033[0m\n");
  
  printf("Procesos activos: \033[1m%zu\033[0m | Mostrando Top %d\n\n", list->count, limit);

  printf("\033[1;33m%-8s %-28s %-8s %12s\033[0m\n", "PID", "NOMBRE", "ESTADO", "RAM (MB)");
  
  printf("------------------------------------------------------------\n");

  if (limit < 0) limit = 0;
  size_t max_rows = (size_t)limit;
  if (list->count < max_rows){
    max_rows = list->count;
  }

  for (size_t i = 0; i < max_rows; i++){
    const Process *p = &list->data[i];
    double ram_mb = p->memory_kb / 1024.0;

    printf("%-8 %-28.28s %-8c %12.2f \n", p->pid, p->name, p->state, ram_mb);
  }
  printf("------------------------------------------------------------\n");
  
  printf("\033[2mControles: [m] Ordenar por RAM  |  [p] Ordenar por PID  |  [q] Salir\033[0m\n");
  
  fflush(stdout);
}
