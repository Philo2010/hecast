#include <stdatomic.h>
#include <stdio.h>
#include <stdio.h>
#include <unistd.h>

void cleansrn() {
    fputs("\033[2J\033[H", stdout);
    fflush(stdout);
}

int main() {
    cleansrn();
    cleansrn();
}