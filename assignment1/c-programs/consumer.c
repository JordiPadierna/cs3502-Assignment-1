#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>

volatile sig_atomic_t running = 1;  // Flag for graceful shutdown
volatile sig_atomic_t print_stats = 0; // Flag for SIGUSR1

int lines = 0;
int chars = 0;

// Handle Ctrl+C
void handle_sigint(int sig) {
    running = 0;
}

// Handle SIGUSR1
void handle_sigusr1(int sig) {
    print_stats = 1;
}

int main() {
    char c;

    // Set up signal handlers
    struct sigaction sa_int, sa_usr1;

    sa_int.sa_handler = handle_sigint;
    sigemptyset(&sa_int.sa_mask);
    sa_int.sa_flags = 0;
    sigaction(SIGINT, &sa_int, NULL);

    sa_usr1.sa_handler = handle_sigusr1;
    sigemptyset(&sa_usr1.sa_mask);
    sa_usr1.sa_flags = 0;
    sigaction(SIGUSR1, &sa_usr1, NULL);

    // Read stdin until EOF or SIGINT
    while (running && read(STDIN_FILENO, &c, 1) > 0) {
        chars++;
        if (c == '\n') lines++;

        // Check if SIGUSR1 requested
        if (print_stats) {
            fprintf(stderr, "Status requested: Lines=%d, Characters=%d\n", lines, chars);
            print_stats = 0;
        }
    }

    // Final stats before exit
    fprintf(stderr, "Final count: Lines=%d, Characters=%d\n", lines, chars);

    return 0;
}

