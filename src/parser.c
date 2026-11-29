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
