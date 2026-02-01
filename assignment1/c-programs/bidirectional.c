#include <stdio.h>

#include <unistd.h>

#include <string.h>

#include <sys/wait.h>



int main() {

    int p2c[2], c2p[2];

    char buffer[100];



    pipe(p2c);

    pipe(c2p);



    pid_t pid = fork();



    if (pid == 0) {

        // Child

        close(p2c[1]);

        close(c2p[0]);



        read(p2c[0], buffer, sizeof(buffer));

        printf("Child got: %s\n", buffer);



        char reply[] = "Hello parent!";

        write(c2p[1], reply, strlen(reply) + 1);



        close(p2c[0]);

        close(c2p[1]);

    } else {

        // Parent

        close(p2c[0]);

        close(c2p[1]);



        char msg[] = "Hello child!";

        write(p2c[1], msg, strlen(msg) + 1);



        read(c2p[0], buffer, sizeof(buffer));

        printf("Parent got: %s\n", buffer);



        close(p2c[1]);

        close(c2p[0]);

        wait(NULL);

    }

    return 0;

}


