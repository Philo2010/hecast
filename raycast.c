//Preforms many of the raycasting oprations that are needed
//Philip Bedrosian COPYRIGHT 2025
#include "raycast.h"
#include "types.h"
#include <math.h>

float get_squared_distance(Point first, Point second) {
    float dx = first.x - second.x;
    float dy = first.y - second.y;
    return dx * dx + dy * dy;
}

Point cast_ray_v(Point player_pos, float angle, float tan_a) {
    Point pos = player_pos;
    int is_above = (angle > M_PI);
    int y_step = is_above ? -64 : 64;
    float tan_a_inv = 1/tan_a;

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


Point cast_ray_h(Point player_pos, float angle, float tan_a) {
    Point pos = player_pos;
    int is_right = (angle > M_PI/2 && angle < M_PI*1.5);
    int x_step = is_right ? -64 : 64;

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



float normalize_angle(float angle) {
    while (angle < 0) angle += 2 * M_PI;
    while (angle >= 2 * M_PI) angle -= 2 * M_PI;
    return angle;
}

//Cast all rays (with points)
void CastRayPoint(Player player, Point points[MAXLINES]) {
    int index = 0;

    //Loop over all rays with slight offsets
    for (float angle =  player.angle - (FOV/2); angle < player.angle + (FOV/2); angle += (FOV/MAXLINES)) {
        //Get the tan of the angle
        float norm_angle = normalize_angle(angle);
        float tan_a = tanf(norm_angle);

        //Preform raycasts
        Point v = cast_ray_v(player.pos, norm_angle, tan_a);
        Point h = cast_ray_h(player.pos, norm_angle, tan_a);

        //Get distances
        float distance_h = get_squared_distance(player.pos, h);
        float distance_v = get_squared_distance(player.pos, v);

        if (distance_v > distance_h) {
            points[index] = h;
        } else {
            points[index] = v;
        }
        index++;
    }
}

void CastRayDistance(Player player, float distance[MAXLINES]) {
    int index = 0;

    //Loop over all rays with slight offsets
    for (float angle =  player.angle - (FOV/2); angle < player.angle + (FOV/2); angle += (FOV/MAXLINES)) {
        //Get the tan of the angle
        float norm_angle = normalize_angle(angle);
        float tan_a = tanf(norm_angle);

        //Preform raycasts
        Point v = cast_ray_v(player.pos, norm_angle, tan_a);
        Point h = cast_ray_h(player.pos, norm_angle, tan_a);

        //Get distances
        float distance_h = get_squared_distance(player.pos, h);
        float distance_v = get_squared_distance(player.pos, v);

        if (distance_v > distance_h) {
            distance[index] = sqrtf(distance_h)* cos(player.angle - norm_angle);
        } else {
            distance[index] = sqrtf(distance_v) * cos(player.angle - norm_angle);
        }
        index++;
    }
}