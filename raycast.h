#ifndef RAYCAST
#define RAYCAST
#include "types.h"
#include <math.h>

void CastRayPoint(Player player, Point points[MAXLINES]);
void CastRayDistance(Player player, float distance[MAXLINES]);

#endif