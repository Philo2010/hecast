#include "raylib.h"
#include "types.h"
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>



float GetDistance(Point first, Point second) {
    float dx = first.x - second.x;
    float dy = first.y - second.y;
    return sqrtf(dx * dx + dy * dy);
}

float GetSquaredDistance(Point first, Point second) {
    float dx = first.x - second.x;
    float dy = first.y - second.y;
    return dx * dx + dy * dy;
}

Point v_next_segment(Point pos, float angle) {
    int y;
    //Vertical distance
    if (angle > PI) {
        //Above
        y = (pos.y / 64)*64;
    } else {
        //Below
        y = ((pos.y / 64)+1)*64;
    }
    const int y_distance = y - pos.y;
    const int x_casted = y_distance/tanf(angle)+pos.x;
        
    return (Point) {x_casted, y};
};

Point h_next_segment(Point pos, float angle) {
    int x;
    //Hoanxtal distance
    if (angle > PI/2 && angle < PI*1.5) {
        x = (pos.x / 64)*64;
    } else {
        x = ((pos.x / 64)+1)*64;
    }
    const int x_distance = x - pos.x;
    const int y_casted = x_distance*tanf(angle)+pos.y;

    return (Point) {x, y_casted};
}

Point cast_ray(Player player) { 
    int should_be_dead = 0;
    int is_not_above = (player.angle < PI)*2-1;
    Point pos = player.pos;
    float tan_a = tanf(player.angle);
    
    
    int y = ((pos.y / 64))*64;;
    int index;

    if (level[((y+is_not_above)/64)*8 + pos.x/64] > 0) {
       y = ((pos.y / 64))*64;
        const int y_distance = y - pos.y;
        const int x_casted = y_distance/tan_a+pos.x;

        int index = ((y+is_not_above)/64)*8 + x_casted/64;

        if (index < 0 || index >= 64 || level[index] > 0 ) {
            return (Point) {x_casted, y};
        }
    }

    //Vertical distance
    while (true) {
        y = ((pos.y / 64)+is_not_above)*64;

        const int y_distance = y - pos.y;
        const int x_casted = y_distance/tan_a+pos.x;

        int index = ((y+is_not_above)/64)*8 + x_casted/64;
        
        if (should_be_dead) {
            break;
        }
        if (index < 0 || index >= 64 || level[index] > 0 ) {
            should_be_dead = 1;
        }
        pos = (Point) {x_casted, y};
    }
    return pos;
}
void printpoint(Point pos) {
    printf("%d, %d\n", pos.x, pos.y);
}

Point cast_ray_sexy(Player player) {
    Point pos = player.pos;
    int is_above = (player.angle > PI);
    int y_step = is_above ? -64 : 64;
    float tan_a_inv = 1/tan(player.angle);

    int y_next = ((pos.y / 64))*64;

    if (is_above) {
        y_next += 64;
    }


    while (true) {
        y_next += y_step;
        
        const int y_distance = y_next - pos.y;
        const int x_next = y_distance*tan_a_inv+pos.x;


        int index = (((y_next)/64)-is_above)*8 + ((x_next/64));

        pos = (Point) {x_next, y_next};

        if (index < 0 || index >= 64 || level[index] > 0 ) {
            break;
        }
    }
    return pos;
}

Point cast_ray_h_sexy(Player player) {
    Point pos = player.pos;
    int is_right = (player.angle > PI/2 && player.angle < PI*1.5);
    int x_step = is_right ? -64 : 64;
    float tan_a = tan(player.angle);

    int x_next = (pos.x/64)*64;

    if (is_right) {
        x_next += 64;
    }

    while (true) {
        x_next += x_step;

        const int x_distance = x_next - pos.x;
        const int y_next = x_distance*tan_a+pos.y;

        int index = (((y_next)/64))*8 + ((x_next/64))-is_right;

        pos = (Point) {x_next, y_next};

        if (index < 0 || index >= 64 || level[index] > 0 ) {
            break;
        }
    }
    return pos;
}

Point cast_ray_h(Player player) {
    int should_be_dead = 0;
    int is_not_right = (!(player.angle > PI/2 && player.angle < PI*1.5))*2-1;
    int is_not_right_index = (!(player.angle > PI/2 && player.angle < PI*1.5))-1.5;
    Point pos = player.pos;
    float tan_a = tanf(player.angle);

    int x = ((pos.x / 64))*64;


    if (level[((pos.y)/64)*8 + ((pos.x)/64)+is_not_right_index] > 0) {
        x = ((pos.x / 64))*64;

        const int x_distance = x - pos.x;
        const int y_casted = x_distance*tan_a+pos.y;

        int index = (((y_casted/64))*8) + (x/64)+is_not_right_index;
        if (index < 0 || index >= 64 || level[index] > 0 ) {
            return (Point) {x, y_casted};
        }
    }

    while (true) {
        x = ((pos.x / 64)+is_not_right)*64;

        const int x_distance = x - pos.x;
        const int y_casted = x_distance*tan_a+pos.y;

        int index = (((y_casted/64))*8) + (x/64)+is_not_right_index;
        
        if (should_be_dead) {
            break;
        }
        if (index < 0 || index >= 64 || level[index] > 0 ) {
            should_be_dead = 1;
        }

        pos = (Point) {x, y_casted};
    }
    return pos;
}
void reset_level() {
    int level_new[] = { //each box is 128 world units
    1, 1,1,1, 1, 1, 1, 1,
    4,0,0,0,0,0,0, 2,
    4,0,0,0,0,0,0, 2,
    4,0,0,0,0,0,0, 2,
    4,0,0,0,0,0,0, 2,
    4,0,0,0,0,0,0, 2,
    4,0,0,0,0,0,0, 2,
    4,3,3,3,3,3,3, 2,
    };  

    memcpy(level, level_new, sizeof(level));
}

void CastRays(Player player) {
    //TODO: Use the raw segment math to be able to fully cast a ray

    //Vertical distance
    Point casted = cast_ray_sexy(player);
    Point casted_h = cast_ray_h_sexy(player);

    //DrawLine(player.pos.x, player.pos.y, casted.x, casted.y, GREEN);

    //printf("%d\n %d\n", casted.x, casted.y);
    //Squared is faster and can comp just fine
    if (GetSquaredDistance(player.pos, casted) > GetSquaredDistance(player.pos, casted_h)) {
        DrawLine(player.pos.x, player.pos.y, casted_h.x, casted_h.y, PURPLE);
    } else {
        DrawLine(player.pos.x, player.pos.y, casted.x, casted.y, PURPLE);
    }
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
    Player player = { {318, 310}, 5.753173};

    InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");

    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second
    //--------------------------------------------------------------------------------------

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
            if (IsKeyDown(KEY_A)) {
                player.angle += 0.1;
            } 
            if (IsKeyDown(KEY_D)) {
                player.angle -= 0.1;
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

            RenderWorld();
            RenderPlayer(player);
            CastRays(player);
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