#include "ncursesWallpaperSwitcher.cpp"

int main() {
  initializeApplication();

  do {
    controlApplicationLoop();
  } while (ch_int != (int)QUIT_CHAR);

  exitApplication();
  return 0;
}
