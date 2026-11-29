#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <sys/select.h>
#include <signal.h>
#include "process.h"

static struct termios orig_termios;
static volatile sig_atomic_t running = 1;

// Restaura la configuración normal de la terminal al cerrar el programa
static void restore_terminal(void) {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
    printf("\033[?25h"); // Vuelve a mostrar el cursor
    fflush(stdout);
}

// Configura la terminal para detectar teclas al instante sin pulsar Enter
static void enable_raw_mode(void) {
    tcgetattr(STDIN_FILENO, &orig_termios);
    atexit(restore_terminal);

    struct termios raw = orig_termios;
    raw.c_lflag &= ~(ECHO | ICANON);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);

    printf("\033[?25l"); // Oculta el cursor para evitar parpadeos
    fflush(stdout);
}

// Captura Ctrl+C para salir limpiamente y liberar memoria
static void handle_sigint(int sig) {
    (void)sig;
    running = 0;
}

// Espera hasta 1 segundo por una tecla sin congelar el refresco de pantalla
static char read_key_timeout(int seconds) {
    fd_set readfds;
    struct timeval tv;

    FD_ZERO(&readfds);
    FD_SET(STDIN_FILENO, &readfds);

    tv.tv_sec = seconds;
    tv.tv_usec = 0;

    int ready = select(STDIN_FILENO + 1, &readfds, NULL, NULL, &tv);
    if (ready > 0 && FD_ISSET(STDIN_FILENO, &readfds)) {
        char c = 0;
        if (read(STDIN_FILENO, &c, 1) == 1) {
            return c;
        }
    }
    return 0;
}

int main(void) {
    ProcessList list;
    init_process_list(&list, 64);

    // Puntero a función: guarda qué criterio de ordenación está activo
    int (*current_comparator)(const void *, const void *) = compare_by_memory;

    signal(SIGINT, handle_sigint);
    enable_raw_mode();

    while (running) {
        fetch_processes(&list);

        // Ordena el vector dinámico usando el puntero a función seleccionado
        qsort(list.data, list.count, sizeof(Process), current_comparator);

        render_table(&list, 15);

        char key = read_key_timeout(1);
        if (key == 'q' || key == 'Q') {
            running = 0;
        } else if (key == 'm' || key == 'M') {
            current_comparator = compare_by_memory;
        } else if (key == 'p' || key == 'P') {
            current_comparator = compare_by_pid;
        }
    }

    free_process_list(&list);
    printf("\nMonitor cerrado correctamente.\n");
    return 0;
}
