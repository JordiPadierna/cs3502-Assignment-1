#include <stdio.h>
#include <unistd.h>
#include <signal.h>
#include <stdlib.h>

volatile sig_atomic_t running = 1;  
volatile sig_atomic_t print_stats = 0; 

int lines = 0;
int chars = 0;

void handle_sigint(int sig) {
    running = 0; 
}

void handle_sigusr1(int sig) {
    print_stats = 1;
}

int main() {
    char c;

   
    struct sigaction sa_int, sa_usr1;
    sa_int.sa_handler = handle_sigint;
    sigemptyset(&sa_int.sa_mask);
    sa_int.sa_flags = 0;
    sigaction(SIGINT, &sa_int, NULL);

    sa_usr1.sa_handler = handle_sigusr1;
    sigemptyset(&sa_usr1.sa_mask);
    sa_usr1.sa_flags = 0;
    sigaction(SIGUSR1, &sa_usr1, NULL);

    
    while (running) {
        ssize_t r = read(STDIN_FILENO, &c, 1);
        if (r > 0) {
            chars++;
            if (c == '\n') lines++;
        } else if (r == 0) {
           
            sleep(1);
        } else {
            perror("read");
            exit(1);
        }

        
       if (print_stats) {
            fprintf(stderr, "Lines: %d\nCharacters: %d\n", lines, chars);
            print_stats = 0; 
        }
    }

   
    fprintf(stderr, "\nConsumer exiting.\nFinal count - Lines: %d, Characters: %d\n", lines, chars);
    return 0;
}

