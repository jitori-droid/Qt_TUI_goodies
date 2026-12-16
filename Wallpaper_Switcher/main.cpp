#include "ncurses_custom_utils.cpp"

int main() {
  initializeApplication();
  refresh();
  wrefresh(wallpaperListingWindow);
  wrefresh(wallpaperViewWindow);

  do {
    controlApplicationLoop();
  } while (ch_int != (int)QUIT_CHAR);

  exitApplication();
  return 0;
}
