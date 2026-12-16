#include "ncurses_custom_utils.cpp"
#include <menu.h>
#include <ncurses.h>

int main() {
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  refresh();
  WINDOW *wallpaperListingWindow = createNewWindow(LINES, 38, 0, 0);
  wprintw(wallpaperListingWindow, "Wallpaper Listing");
  wrefresh(wallpaperListingWindow);
  WINDOW *wallpaperViewWindow = createNewWindow(LINES, COLS - 38, 0, 38);
  wprintw(wallpaperViewWindow, "Wallpaper View");
  wrefresh(wallpaperViewWindow);

  pathVector wallpaperFiles = getFilePaths(wallpaperDirectoryPath);
  ITEM **wallpaperFileItems = createItemsOutOfFilePaths(wallpaperFiles);
  MENU *wallpaperFileMenu = new_menu((ITEM **)wallpaperFileItems);
  post_menu(wallpaperFileMenu);
  refresh();

  int ch_int;
  do {
    ch_int = getch();
    if ((int)ch_int == KEY_RESIZE) {
      resizeUpdateWindow(wallpaperListingWindow, LINES, 38, 0, 0);
      resizeUpdateWindow(wallpaperViewWindow, LINES, COLS - 38, 0, 38);
    }
  } while (ch_int != (int)QUIT_CHAR);
  destroyWindow(wallpaperListingWindow);
  destroyWindow(wallpaperViewWindow);
  for (int itemNumber = 0; itemNumber < wallpaperFiles.size(); itemNumber++) {
    ITEM *item = wallpaperFileItems[itemNumber];
    free_item(item);
  }
  free_menu(wallpaperFileMenu);
  endwin();
  return 0;
}
