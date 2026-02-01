#include <stdio.h>
#include <unistd.h>

int main() {
    char c;
    int lines = 0, chars = 0;

    while (read(STDIN_FILENO, &c, 1) > 0) {
        chars++;
        if (c == '\n') lines++;
    }

    fprintf(stderr, "Lines: %d\nCharacters: %d\n", lines, chars);
    return 0;
}
