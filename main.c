#include <stdio.h>
#include <stdlib.h>
//Hecast named after heman
//256 lines for now
#include "types.h"





// * Real work hourse, will call a bunch of stuff to get shit done
int find_distance(Player player, int line) {
    if (line > MAXLINES) {
        printf("ERR: line index was out of postion!\n");
        exit(1);
    }

    float line_offset = line * (FOV/MAXLINES);
    float vec_direction = player.angle - (FOV/2) + line_offset;

    
}

void CastRays(Player player) {
    Point castedpoint = player.pos;
    float angle = player.angle - (FOV/2);

    for (float angle =  player.angle - (FOV/2); angle < player.angle + (FOV/2); angle += (FOV/2)) {
        
    }
}

int main() {

    printf("Hello World\n");
}