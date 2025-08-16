#ifndef types
#define types
#define MAXLINES 256
#define FOV 1.5708
#define MOVESTEP 10
#define LINESIZE 200
#define true 1
#define false 0

extern int level[];

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point pos;
    float angle; //rad
} Player;


#endif