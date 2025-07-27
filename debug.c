#include "raylib.h"
#include "types.h"
#include <math.h>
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

Point cast_ray(Player player) { //TODO Fis hortals
    int should_be_dead = 0;
    int is_not_above = (player.angle < PI);
    printf("%d\n", !is_not_above);
    Point pos = player.pos;
    
    int y;
    //Vertical distance
    static int ray_steps = 0;
    while (true) {
        y = ((pos.y / 64)+is_not_above)*64;

        const int y_distance = y - pos.y;
        float tan_a = tanf(player.angle);
        if (fabs(tan_a) < 1e-4f) {
            tan_a = 0;
            printf("zeroed!\n");
        }
        const int x_casted = y_distance/tan_a+pos.x;

        int index = ((y+!is_not_above)/64)*8 + x_casted/64;
        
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
    Point casted = cast_ray(player);
    Point casted_h = h_next_segment(player.pos, player.angle);

    DrawLine(player.pos.x, player.pos.y, casted.x, casted.y, GREEN);

    //printf("%d\n %d\n", casted.x, casted.y);
    //Squared is faster and can comp just fine
    /*
    if (GetSquaredDistance(casted, player.pos) > GetSquaredDistance(casted_h, player.pos)) {
        DrawLine(player.pos.x, player.pos.y, casted_h.x, casted_h.y, GREEN);
    } else {
        DrawLine(player.pos.x, player.pos.y, casted.x, casted.y, GREEN);
    }
    */
}


void RenderWorld() {
    int index = 0;

    while (index < 64) {
        int y = (index / 8) * 64;
        int x = (index % 8) * 64;
        switch (level[index]) {
            case 1:
                DrawRectangle(x, y, 64, 64, BLACK);
                break;
            case 2:
                DrawRectangle(x, y, 64, 64, RED);
                break;
            case 3: 
                DrawRectangle(x, y, 64, 64, GREEN);
                break;
            case 4:
                DrawRectangle(x, y, 64, 64, BLUE);
                break;
            default:
                break;
        }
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
    Player player = { { 129, 128}, 1};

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
                reset_level();
            }

            if (player.angle > 2*PI) {
                player.angle = 0;
            } else if (player.angle < 0) {
                player.angle = 2*PI;
            }

            RenderWorld();
            RenderPlayer(player);
            CastRays(player);
            printf("%f\n", player.angle);

        EndDrawing();
        //----------------------------------------------------------------------------------

    }

    // De-Initialization
    //--------------------------------------------------------------------------------------
    CloseWindow();        // Close window and OpenGL context
    //--------------------------------------------------------------------------------------

    return 0;
}