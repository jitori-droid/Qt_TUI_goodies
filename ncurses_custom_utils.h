#ifndef NCURSES_CUSTOM_UTILITIES_H
#define NCURSES_CUSTOM_UTILITIES_H
#include <ncurses.h>

WINDOW *createNewWindow (int height, int width, int starty, int startx);
void destroyWindow (WINDOW *localWindow);
void resizeUpdateWindow (WINDOW *localWindow);

#endif
