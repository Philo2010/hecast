#include "input.h"

void enable_raw_mode() {
    struct termios tty;
    tcgetattr(STDIN_FILENO, &tty);           // get current terminal attributes
    tty.c_lflag &= ~(ICANON | ECHO);         // disable canonical mode and echo
    tcsetattr(STDIN_FILENO, TCSANOW, &tty);  // set attributes immediately
}

void disable_raw_mode() {
    struct termios tty;
    tcgetattr(STDIN_FILENO, &tty);
    tty.c_lflag |= (ICANON | ECHO);          // re-enable canonical mode and echo
    tcsetattr(STDIN_FILENO, TCSANOW, &tty);
}