#include "render.h"

void cleansrn() {
    fputs("\033[H", stdout);
    fflush(stdout);
}

void drawscreen(float distance[MAXLINES]) {
    
    int y_starts[MAXLINES];
    int y_ends[MAXLINES];

    //Loop over to get all distances
    for (int i = 0; i < MAXLINES; i++) {
        float line_height = 60.f * SCREENHEIGHT / distance[i];
        y_starts[i] = (int) SCREENHEIGHT / 2 - line_height / 2;
        y_ends[i]   = (int) SCREENHEIGHT / 2 + line_height / 2;
    }

    for (int y = 0; y < SCREENHEIGHT; y++) {
        char line[MAXLINES+1];
        for (int x = 0; x < MAXLINES; x++) {
            if (y >= y_starts[x] && y <= y_ends[x]) {
                line[x] = '@';
            } else {
                line[x] = '_';
            }
        }
        line[MAXLINES] = '\0';
        puts(line);
    }

    fflush(stdout);
}