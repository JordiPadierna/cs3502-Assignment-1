#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <getopt.h>
#include <fcntl.h>
#include <signal.h>


volatile sig_atomic_t shutdown_flag = 0;

void handle_sigint(int sig) {
    shutdown_flag = 1;
}

int main(int argc, char *argv[]) {
    int opt;
    char *filename = NULL;
    int buffer_size = 4096;
    int input_fd = STDIN_FILENO;


    struct sigaction sa;
    sa.sa_handler = handle_sigint;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGINT, &sa, NULL);


    while ((opt = getopt(argc, argv, "f:b:")) != -1) {
        switch (opt) {
            case 'f':
                filename = optarg;
                break;
            case 'b':
                buffer_size = atoi(optarg);
                break;
            default:
                fprintf(stderr, "Usage: %s [-f file] [-b size]\n", argv[0]);
                exit(1);
        }
    }


    if (filename != NULL) {
        input_fd = open(filename, O_RDONLY);
        if (input_fd < 0) {
            perror("Error opening file");
            exit(1);
        }
    }

    char *buffer = malloc(buffer_size);
    ssize_t bytes_read;


    while (!shutdown_flag && (bytes_read = read(input_fd, buffer, buffer_size)) > 0) {
        if (write(STDOUT_FILENO, buffer, bytes_read) != bytes_read) {
            perror("Error writing to pipe");
            break;
        }
    }


    free(buffer);
    if (filename != NULL) {
        close(input_fd);
    }

    return 0;
}
