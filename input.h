#ifndef INPUT
#define INPUT
#include <stdio.h>
#include <termios.h>
#include <unistd.h>

void enable_raw_mode();

void disable_raw_mode();
#endif