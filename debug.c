#include "raylib.h"
#include "types.h"
#include <stdio.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "raycast.h"
#define SCREENHEIGHT 50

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


void RenderWorld() {
    int index = 0;

    while (index < 64) {
        int y = (index / 8) * 64;
        int x = (index % 8) * 64;
        Rectangle rec = {x, y, 64, 64};
        switch (level[index]) {
            case 1:
                DrawRectangleRec(rec, BLACK);
                break;
            case 2:
                DrawRectangleRec(rec, RED);
                break;
            case 3: 
                DrawRectangleRec(rec, GREEN);
                break;
            case 4:
                DrawRectangleRec(rec, BLUE);
                break;
            default:
                break;
        }
        DrawRectangleLinesEx(rec, 1, BLACK);
        index++;
    }
}

#define PLAYER_BODY_RADUIS 15
#define PLAYER_EYE_WIDTH 10
#define PLAYER_EYE_HEIGHT 20

void RenderPlayer(Player player) {

    //Draw body
    DrawCircle(player.pos.x - (float) PLAYER_EYE_WIDTH/2, player.pos.y, PLAYER_BODY_RADUIS, ORANGE);

    //Have to convert to deg as raylib is a fucking shithead
    float deg = (player.angle * 180/PI) - 90; //TODO: Improve

    Rectangle rec = {player.pos.x - (float) PLAYER_EYE_WIDTH/2 , (player.pos.y), PLAYER_EYE_WIDTH, PLAYER_EYE_HEIGHT};
    DrawRectanglePro(rec,(Vector2) {(float)PLAYER_EYE_WIDTH/2, 0}, deg, GREEN);
}

//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    // Initialization
    //--------------------------------------------------------------------------------------
    const int screenWidth = 512;
    const int screenHeight = 512;
    Player player = { {168, 360}, 2*PI};

    InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");

    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

    //float distance_pre[MAXLINES];
    //CastRayDistance(player, distance_pre);
    //drawscreen(distance_pre);

    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // Update
        //----------------------------------------------------------------------------------
        //----------------------------------------------------------------------------------
        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(RAYWHITE);
            //player.angle += 0.1;

            if (IsKeyDown(KEY_UP)) {
                player.pos.y -= MOVESTEP;
            }
            if (IsKeyDown(KEY_DOWN)) {
                player.pos.y += MOVESTEP;
            }
            if (IsKeyDown(KEY_LEFT)) {
                player.pos.x -= MOVESTEP;
            }
            if (IsKeyDown(KEY_RIGHT)) {
                player.pos.x += MOVESTEP;
            }
            if (IsKeyDown(KEY_W)) {
                player.pos.x += MOVESTEP * cosf(player.angle);
                player.pos.y += MOVESTEP * sinf(player.angle);
            }
            if (IsKeyDown(KEY_S)) {
                player.pos.x -= MOVESTEP * cosf(player.angle);
                player.pos.y -= MOVESTEP * sinf(player.angle);
            }
            if (IsKeyDown(KEY_A)) {
                player.angle -= 0.1;
            } 
            if (IsKeyDown(KEY_D)) {
                player.angle += 0.1;
            } 
            if (IsKeyDown(KEY_E)) {
                printf("%f\n", player.angle);
                printf("%d, %d\n", player.pos.x, player.pos.y);
            }

            if (player.angle > 2*PI) {
                player.angle = 0;
            } else if (player.angle < 0) {
                player.angle = 2*PI;
            }
            /*
            RenderWorld();
            RenderPlayer(player);
            Point points[MAXLINES];
            CastRayPoint(player, points);

            for (int i = 0; i < MAXLINES; i++) {
                DrawLine(player.pos.x, player.pos.y, points[i].x, points[i].y, RED);
            }*/

            float distance[MAXLINES];
            RenderWorld();
            RenderPlayer(player);

            CastRayDistance(player, distance);

            int index = 0;
            for (int i = 0; i < screenWidth; i += screenWidth/MAXLINES) {
                    float line_height = 20.f * screenHeight / distance[index];
                    int y_start = screenHeight / 2 - line_height / 2;
                    int y_end   = screenHeight / 2 + line_height / 2;
                DrawLine(i, y_start, i, line_height+y_end, RED);
                index++;
            }

            cleansrn();
            drawscreen(distance);
            

            //printf("%f\n", player.angle);

        EndDrawing();
        //----------------------------------------------------------------------------------

    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}