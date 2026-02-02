#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <getopt.h>
#include <signal.h>
#include <string.h>


volatile sig_atomic_t shutdown_flag = 0;
long line_count = 0;
long char_count = 0;


void handle_sigint(int sig) {
    shutdown_flag = 1;
}

void handle_sigusr1(int sig) {
    fprintf(stderr, "\n[SIGUSR1] Current Stats: %ld lines, %ld chars\n", line_count, char_count);
}

int main(int argc, char *argv[]) {
    int opt;
    int max_lines = -1;
    int verbose = 0;
    char buffer[4096];


    struct sigaction sa_int, sa_usr1;
    sa_int.sa_handler = handle_sigint;
    sigemptyset(&sa_int.sa_mask);
    sa_int.sa_flags = 0;
    sigaction(SIGINT, &sa_int, NULL);

    sa_usr1.sa_handler = handle_sigusr1;
    sigemptyset(&sa_usr1.sa_mask);
    sa_usr1.sa_flags = 0;
    sigaction(SIGUSR1, &sa_usr1, NULL);


    while ((opt = getopt(argc, argv, "n:v")) != -1) {
        switch (opt) {
            case 'n':
                max_lines = atoi(optarg);
                break;
            case 'v':
                verbose = 1;
                break;
            default:
                fprintf(stderr, "Usage: %s [-n max] [-v]\n", argv[0]);
                exit(1);
        }
    }


    while (!shutdown_flag && fgets(buffer, sizeof(buffer), stdin)) {
        line_count++;
        char_count += strlen(buffer);

        if (verbose) {
   
            fprintf(stderr, "%s", buffer); 
        }

        if (max_lines > 0 && line_count >= max_lines) {
            break;
        }
usleep(1000);
    }


    fprintf(stderr, "\n--- Final Statistics ---\n");
    fprintf(stderr, "Total Lines: %ld\n", line_count);
    fprintf(stderr, "Total Chars: %ld\n", char_count);

    if (shutdown_flag) {
        fprintf(stderr, "Process terminated gracefully via SIGINT.\n");
    }

    return 0;
}
