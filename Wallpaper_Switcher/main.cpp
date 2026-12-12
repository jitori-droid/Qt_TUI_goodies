#include "ncurses_custom_utils.cpp"
#include <menu.h>
#include <ncurses.h>

int
main ()
{
  initscr ();
  cbreak ();
  noecho ();
  keypad (stdscr, TRUE);
  refresh ();
  WINDOW *wallpaperListingWindow = create_newwin (LINES, 38, 0, 0);
  wprintw (wallpaperListingWindow, "Wallpaper Listing");
  wrefresh (wallpaperListingWindow);
  WINDOW *wallpaperViewWindow = create_newwin (LINES, COLS - 38, 0, 38);
  wprintw (wallpaperViewWindow, "Wallpaper View");
  wrefresh (wallpaperViewWindow);

  char ch;
  do
    {
      ch = getch ();
    }
  while (ch != QUIT_CHAR);
  destroy_win (wallpaperListingWindow);
  destroy_win (wallpaperViewWindow);
  endwin ();
  return 0;
}
