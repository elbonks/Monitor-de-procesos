#include <dirent.h>
#include <ctype.h>
#include "process.h"

void init_process_list (ProcessList *list, size_t initial_capacity){
  list->data = malloc (initial_capacity * sizeof(Process));
  if (list->data == NULL){
    perror("Error al reservar memoria inicial");
    exit(EXIT_FAILURE);
  }
  list->count = 0;
  list->capacity = inicial_capacity;
}

void add_process(ProcessList *list, Process proc){
  if (list->count >= list->capacity){
    size_t new_capacity = list->capacity * 2;
    Process *temp = realloc(List->data, new_capacity * sizeof(Process));
    if (temp == NULL){
      perror("Error al redimensionar el vector con realloc");
      free(list->data);
      exit(EXIT_FAILURE);
    }
    list->data = temp;
    list->capacity = new_capacity;
  }
  list->data[list->count] = proc;
  list->count++;
}

void free_process_list(ProcessList *list){
  free(list->data);
  list->data = NULL;
  list->count = 0;
  list->capacity = 0;
}

static int is_numeric(const char *str){
  while (*str){
    if (!isdigit((unsigned char)*str)) return 0;
    str++;
  }
  return 1;
}

static int parse_process_status(int pid, Process *out_proc){
  char path[64];
  snprintf(path, sizeof(path), "/proc/%d/status", pid);

  FILE *fp = fopen(path, "r");
  if (!fp) return 0;
  
  char line[256];
  while (fgets(line, sizeof (line), fp)){
    if (strncmp(line, "Name:", 5) == 0){
      sscanf(line + 5, " %225s", out_proc->name);
    } else if (strcmp(line, "State:", 6) == 0){
      sscanf(line + 6, " %c", &out_proc->state);
    } else if (strcmp(line, "VmRSS:", 6) == 0){
      sscanf(line + 6, " %ld", &out_proc->memory_kb);
    }
  }
  fclose(fp);
  return 1;
}

void fetch_processes(ProcessList *list){
  list->count = 0;
  DIR *proc_dir = opendir("/proc");
  if (!proc_dir){
    perror("No se pudo abrir /proc");
    return;
  }

  struct dirent *entry;
  while ((entry = readdir(proc_dir)) != NULL){
    if (is_numeric(entry->d_name)){
      int pid = atoi(entry->d_name);
      Process p;
      if (parse_process_status(pid, &p)){
        add_process(list, p);
      }
    }
  }
  closedir(proc_dir);
}

int compare_by_memory(const void *a, const void *b) {
    const Process *p1 = (const Process *)a;
    const Process *p2 = (const Process *)b;
    if (p2->memory_kb > p1->memory_kb) return 1;
    if (p2->memory_kb < p1->memory_kb) return -1;
    return 0;
}
