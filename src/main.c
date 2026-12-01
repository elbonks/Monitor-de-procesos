#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <sys/select.h>
#include <signal.h>
#include "process.h"

static struct termios orig_termios;
static volatile sig_atomic_t running = 1;
static int terminal_configured = 0;

static void restore_terminal(void) {
    if (terminal_configured) {
        (void)tcsetattr(STDIN_FILENO, TCSAFLUSH, &original_terminal);
        terminal_configured = 0;
    }
    printf("\033[?25h\033[0m");
    fflush(stdout);
}

static void enable_raw_mode(void) {
    if (!isatty(STDIN_FILENO) || tcgetattr(STDIN_FILENO, &original_terminal) == -1) {
        return 0;
    }

    struct termios raw = original_terminal;
    raw.c_lflag &= (tcflag_t) ~(ECHO | ICANON);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 0;

    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw) == -1) return 0;
    terminal_configured = 1;
    if (atexit(restore_terminal) != 0) {
        restore_terminal();
        return 0;
    }

    printf("\033[?25l");
    fflush(stdout);
    return 1;
}

static void handle_sigint(int sig) {
    (void)signal_number;
    running = 0;
}

static char read_key_timeout(void){
    fd_set readfds;
    FD_ZERO(&readfds);
    FD_SET(STDIN_FILENO, &readfds);

    struct timeval timeout = { .tv_sec = 1, .tv_usec = 0 };
    int result = select(STDIN_FILENO + 1, &readfds, NULL, NULL, &timeout);
    if (result > 0 && FD_ISSET(STDIN_FILENO, &readfds)) {
        char key;
        if (read(STDIN_FILENO, &key, 1) == 1) return key;
    }
    return '\0';
}

int main(void){
    ProcessList list;
    if (!init_process_list(&list, 64)) return EXIT_FAILURE;

    int (*comparator)(const void *, const void *) = compare_by_memory;
    char sort_mode = 'm';
    struct sigaction action = {0};
    action.sa_handler = handle_sigint;
    sigemptyset(&action.sa_mask);
    (void)sigaction(SIGINT, &action, NULL);

    int interactive = enable_raw_mode();
    if (!interactive) {
        fprintf(stderr, "Aviso: no se pudo activar el modo interactivo de la terminal.\n");
        free_process_list(&list);
        return EXIT_FAILURE;
    }

    while (running) {
        fetch_processes(&list);
        qsort(list.data, list.count, sizeof(*list.data), comparator);
        render_table(&list, 15, sort_mode);

        char key = read_key_timeout();
        if (key == 'q' || key == 'Q') {
            running = 0;
        } else if (key == 'm' || key == 'M') {
            comparator = compare_by_memory;
            sort_mode = 'm';
        } else if (key == 'p' || key == 'P') {
            comparator = compare_by_pid;
            sort_mode = 'p';
        }
    }

    free_process_list(&list);
    printf("\nMonitor cerrado correctamente.\n");
    return EXIT_SUCCESS;
}
}
