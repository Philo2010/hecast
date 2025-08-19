#include <stdatomic.h>
#include <stdio.h>
#include <stdio.h>
#include <unistd.h>
#define SCREENWIDTH 256
#define SCREENHEIGHT 312
#include "types.h"

void cleansrn() {
    fputs("\033[2J\033[H", stdout);
    fflush(stdout);
}

void drawscreen(float distance[MAXLINES]) {
    int index = 0;
    int line_offset =0;
    int pos[MAXLINES*2];
    for (int i = 0; i < SCREENWIDTH; i += SCREENWIDTH/MAXLINES) {
        float line_height = 30.0f * SCREENWIDTH / distance[index];
        int y_start = SCREENHEIGHT / 2 - line_height / 2;
        int y_end   = SCREENHEIGHT / 2 + line_height / 2;
        pos[i] = y_start;
        pos[i+1] = y_end;
        index++;
    }

    for (int i = 0; i < SCREENHEIGHT * SCREENWIDTH; i++) {
        int y = i / SCREENWIDTH;
        int x = i % SCREENWIDTH;
        if (x == 1) {
            fputs("\n", stdout);
        }

        if (pos[x] < y && pos[x+1] > y) {
            fputs("@", stdout);
        } else {
            fputs(" ", stdout);
        }
    }

}

int main() {
    cleansrn();
    cleansrn();
}