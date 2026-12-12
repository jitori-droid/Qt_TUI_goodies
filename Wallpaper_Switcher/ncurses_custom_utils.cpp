#ifndef NCURSES_CUSTOM_UTILS
#define NCURSES_CUSTOM_UTILS
#include "../ncurses_custom_utils.h"
#include <ncurses.h>

#define QUIT_CHAR 'q'

WINDOW *
createNewWindow (int height, int width, int startY, int startX)
{
  WINDOW *localWindow;

  localWindow = newwin (height, width, startY, startX);
  box (localWindow, 0, 0);
  wrefresh (localWindow); /* Show that box 		*/

  return localWindow;
}

void
destroyWindow (WINDOW *localWindow)
{
  /* box(localWindow, ' ', ' '); : This won't produce the desired
   * result of erasing the window. It will leave it's four corners
   * and so an ugly remnant of window.
   */
  wborder (localWindow, ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ');
  /* The parameters taken are
   * 1. win: the window on which to operate
   * 2. ls: character to be used for the left side of the window
   * 3. rs: character to be used for the right side of the window
   * 4. ts: character to be used for the top side of the window
   * 5. bs: character to be used for the bottom side of the window
   * 6. tl: character to be used for the top left corner of the window
   * 7. tr: character to be used for the top right corner of the window
   * 8. bl: character to be used for the bottom left corner of the window
   * 9. br: character to be used for the bottom right corner of the window
   */
  wrefresh (localWindow);
  delwin (localWindow);
}

void
resizeUpdateWindow (WINDOW *localWindow, int lines, int columns, int startY,
                    int startX)
{
  wresize (localWindow, lines, columns);
  mvwin (localWindow, startY, startX);
  redrawwin (localWindow);
  wrefresh (localWindow);
}

#endif
