#include <stdio.h>
#include <stdlib.h>
#include <math.h>
//Hecast named after heman
//256 lines for now
#include "input.h"
#include "raycast.h"
#include "render.h"
#include "types.h"


int main() {
    //Init
    Player player = { {168, 360}, 2*M_PI};
    enable_raw_mode();

    while (1) {

        //Check input
        char c;
        if (read(STDIN_FILENO, &c, 1) > -1) {
            switch (c) {
            case 'w':
                player.pos.x += MOVESTEP * cosf(player.angle);
                player.pos.y += MOVESTEP * sinf(player.angle);
                break;
            case 's':
                player.pos.x -= MOVESTEP * cosf(player.angle);
                player.pos.y -= MOVESTEP * sinf(player.angle);
                break;
            case 'a':
                player.angle -= 0.1;
                break;
            case 'd':
                player.angle += 0.1;
                break;
            }
        }

        //Normalize angle
        if (player.angle > 2*M_PI) {
            player.angle = 0;
        } else if (player.angle < 0) {
            player.angle = 2*M_PI;
        }

        float distance[MAXLINES];

        CastRayDistance(player, distance);

        cleansrn();
        drawscreen(distance);
    }

    disable_raw_mode();
}