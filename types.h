#ifndef types
#define types
#define MAXLINES 256
#define FOV 1.5708
#define MOVESTEP 10

int level[] = { //each box is 128 world units
    1, 1,1,1, 1, 1, 1, 1,
    4,0,0,0,0,0,0, 2,
    4,0,0,0,0,0,0, 2,
    4,0,0,0,0,0,0, 2,
    4,0,0,0,0,0,0, 2,
    4,0,0,0,0,0,0, 2,
    4,0,0,0,0,0,0, 2,
    4,3,3,3,3,3,3, 2,
};

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point pos;
    float angle; //rad
} Player;

#endif