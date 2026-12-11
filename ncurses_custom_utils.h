#ifndef NCURSES_CUSTOM_UTILITIES_H
#define NCURSES_CUSTOM_UTILITIES_H
#include <ncurses.h>

WINDOW *create_newwin (int height, int width, int starty, int startx);
void destroy_win (WINDOW *local_win);

#endif
