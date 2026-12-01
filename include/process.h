#ifndef PROCESS_H
#define PROCESS_H

#include <stddef.h>
#include <stdlib.h>

typedef struct {
  int pid;
  char name[256];
  char state;
  unsigned long memory_kb;
} Process;

typedef struct {
  Process *data;
  size_t count;
  size_t capacity;
} ProcessList;

void init_process_list (ProcessList *list, size_t initial_capacity);
void add_process (ProcessList *list, Process proc);
void free_process_list (ProcessList *list);

void fetch_processes (ProcessList *list);

int compare_by_memory (const void *a, const void *b);
int compare_by_pid (const void *a, const void *b);

void render_table (const ProcessList *list, int limit);
void render_table(const ProcessList *list, int limit, char sort_mode);

#endif
