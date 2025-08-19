#ifndef RENDER
#define RENDER
#include <stdatomic.h>
#include <stdio.h>
#include <stdio.h>
#include <unistd.h>
#include "types.h"
#define SCREENHEIGHT 50

void cleansrn();
void drawscreen(float distance[MAXLINES]);

#endif