#ifndef NCURSES_CUSTOM_UTILS
#define NCURSES_CUSTOM_UTILS
#include "../ncurses_custom_utils.hpp"
#include <filesystem>
#include <menu.h>
#include <ncurses.h>
#include <string>
#include <sys/stat.h>
#include <vector>

#define QUIT_CHAR 'q'
using pathVector = std::vector<std::string>;

#ifdef _WIN32
#include <Lmcons.h>
#include <windows.h>

char usernameCharacters[UNLEN + 1];
DWORD usernameLength = (UNLEN + 1);
GetUserName(usernameCharacters, &usernameLength);
std::string username = usernameCharacters;
std::string wallpaperDirectoryPath =
    "C:\\Users\\" + username + "\\Pictures\\Wallpapers"
#else
#include <unistd.h>

char usernameCharacters[256];
int result = getlogin_r(usernameCharacters, 256);
std::string username = usernameCharacters;
std::string wallpaperDirectoryPath =
    "/home/" + username + "/Pictures/Wallpapers";
#endif
    ; // In this ifdef else block all the os specific code should be inserted

pathVector getFilePaths(std::string pathToDirectory) {

  struct stat fileMetadata;
  pathVector filePaths;

  for (const auto &entryInDirectory :
       std::filesystem::directory_iterator(pathToDirectory)) {

    std::filesystem::path entryPath = entryInDirectory.path();
    std::string entryPathString = entryPath.string();
    const char *entryPathCString = entryPathString.c_str();

    if ((stat(entryPathCString, &fileMetadata) == 0) &&
        !(fileMetadata.st_mode & S_IFDIR)) {
      filePaths.push_back(entryPathString);
    }
  }

  return filePaths;
}

ITEM **createItemsOutOfFilePaths(const pathVector &filePaths) {
  ITEM **ItemsOfFilePaths;
  int numberOfPaths = filePaths.size();
  ItemsOfFilePaths = (ITEM **)calloc(numberOfPaths + 1, sizeof(ITEM *));

  for (int pathNumber = 0; pathNumber < numberOfPaths; pathNumber++) {
    const char *currentPath = filePaths[pathNumber].c_str();
    ItemsOfFilePaths[pathNumber] = new_item(currentPath, currentPath);
  }

  ItemsOfFilePaths[numberOfPaths] = (ITEM *)NULL;

  return ItemsOfFilePaths;
}

WINDOW *createNewWindow(int height, int width, int startY, int startX) {
  WINDOW *localWindow;

  localWindow = newwin(height, width, startY, startX);
  box(localWindow, 0, 0);
  wrefresh(localWindow); /* Show that box 		*/

  return localWindow;
}

void destroyWindow(WINDOW *localWindow) {
  /* box(localWindow, ' ', ' '); : This won't produce the desired
   * result of erasing the window. It will leave it's four corners
   * and so an ugly remnant of window.
   */
  wborder(localWindow, ' ', ' ', ' ', ' ', ' ', ' ', ' ', ' ');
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
  wrefresh(localWindow);
  delwin(localWindow);
}

void resizeUpdateWindow(WINDOW *localWindow, int lines, int columns, int startY,
                        int startX) {
  wresize(localWindow, lines, columns);
  mvwin(localWindow, startY, startX);
  redrawwin(localWindow);
  wrefresh(localWindow);
}

WINDOW *wallpaperListingWindow;
WINDOW *wallpaperViewWindow;
ITEM **wallpaperFileItems;
MENU *wallpaperFileMenu;
pathVector wallpaperFiles;
int ch_int;

void initializeApplication() {
  initscr();
  cbreak();
  noecho();
  keypad(stdscr, TRUE);
  wallpaperListingWindow = createNewWindow(LINES, 38, 0, 0);
  wprintw(wallpaperListingWindow, "Wallpaper Listing");
  wallpaperViewWindow = createNewWindow(LINES, COLS - 38, 0, 38);
  wprintw(wallpaperViewWindow, "Wallpaper View");

  wallpaperFiles = getFilePaths(wallpaperDirectoryPath);
  wallpaperFileItems = createItemsOutOfFilePaths(wallpaperFiles);
  wallpaperFileMenu = new_menu((ITEM **)wallpaperFileItems);
  post_menu(wallpaperFileMenu);

  refresh();
  wrefresh(wallpaperListingWindow);
  wrefresh(wallpaperViewWindow);
}

void controlApplicationLoop() {
  ch_int = getch();
  if ((int)ch_int == KEY_RESIZE) {
    resizeUpdateWindow(wallpaperListingWindow, LINES, 38, 0, 0);
    resizeUpdateWindow(wallpaperViewWindow, LINES, COLS - 38, 0, 38);
  }
}

void exitApplication() {
  destroyWindow(wallpaperListingWindow);
  destroyWindow(wallpaperViewWindow);
  for (int itemNumber = 0; itemNumber < wallpaperFiles.size(); itemNumber++) {
    ITEM *item = wallpaperFileItems[itemNumber];
    free_item(item);
  }
  free_menu(wallpaperFileMenu);
  endwin();
}
#endif
