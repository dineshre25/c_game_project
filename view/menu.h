//
// Created by eii on 11/4/25.
//

#ifndef MENU_H_
#define MENU_H_

#include "display.h"

#include <SFML/Audio.h>

typedef struct {
  sfTexture *tex;
  sfSprite *spt;
  sfIntRect *rect;
}Backg;

typedef struct {
  sfTexture *tex;
  sfSprite *spt;
  sfIntRect *rect;
}Button;

typedef struct {
  sfTexture *tex;
  sfSprite *spt;
  sfIntRect *rect;
}Case;

typedef struct {
  Backg *backg;
  Button *btnStart;
  Button *btnExit;
}Home;

typedef struct {
  Backg *backg;
  Case **tabCase;
  int *nbtabCase;
  Button *btnHome;
}Menu;

typedef struct {
  Button *backg;
  Button *btnMenu;
  Button *btnPlay;
  Button *btnExit;
}MenuPause;

typedef struct {
  Backg *backg;
  Button *btnPlay;
  Button *btnMenu;
}MenuWin;

typedef struct {
  Backg *backg;
  Button *btnTryAgain;
  Button *btnMenu;
}MenuLose;

typedef struct {
  Button *backg;
  Button *btnLevel;
  Button *btnCharac1;
  Button *btnCharac2;
  Button *btnCharac3;
  Button *btnCharac4;
}MenuCharac;

typedef enum {
  STATE_EXIT = 0,
  STATE_HOME = 1,
  STATE_MENU = 2,
  STATE_MENUC = 3,
  STATE_GAME = 4,
  STATE_MENUWIN = 5,
  STATE_MENULOSE = 6,
  STATE_LEVEL1 = 30,
  STATE_LEVEL2 = 31,
  STATE_LEVEL3 = 32,
} GameState;



Home *initHome(Backg *backg, Button *btnStart, Button *btnExit);
Menu *initMenu(Backg *backg, Button *btnHome);
MenuPause *initMenuPause(Button *backg, Button *btnPlay, Button *btnMenu, Button *btnExit);
MenuWin *initMenuWin(Button *backg, Button *btnPlay, Button *btnMenu);
MenuLose *initMenuLose(Button *backg, Button *btnTryAgain, Button *btnMenu);
MenuCharac *initMenuCharac(Button *backg, Button *btnLevel, Button *btnCharac1, Button *btnCharac2, Button *btnCharac3, Button *btnCharac4);
Backg *initBackg(sfRenderWindow *window, char *path, sfVector2f posInImage, int width, int height);
Button *initButton(char *path, sfVector2f posInImage, int width, int height, sfVector2f scale, sfVector2f posInWindow);
Case *initCase(char *path, sfVector2f posInImage, int width, int height, sfVector2f scale, sfVector2f posInWindow);
void display_cases(const Menu *menu, sfRenderWindow *window, sfColor color);

void destroy_Home(Home *home);
void destroy_Menu(Menu *menu);
void destroy_MenuPause(MenuPause *menuP);
void destroy_MenuWin(MenuWin *menuW);
void destroy_MenuLose(MenuLose *menuL);
void destroy_MenuCharac(MenuCharac *menuC);
void destroy_Backg(Backg *bg);
void destroy_Button(Button *btn);
void destroy_Case(Case *c);
void destroy_TabCase(Menu *menu);

void add_TabCase(Menu *menu, Case *newcase);
void pressButtonHome(sfRenderWindow *window,Home *home, sfSprite *sprite, sfVector2f scale);
void pressButtonMenu(sfRenderWindow *window,Menu *menu, sfSprite *sprite, sfVector2f scale);
void pressButtonMenuPause(sfRenderWindow *window, MenuPause *menuP, sfSprite *sprite, sfVector2f scale);

int home_loop(sfRenderWindow *window);
int menu_loop(sfRenderWindow *window);
int menuPause_loop(sfRenderWindow *window);
int menuWin_loop(sfRenderWindow *window, double chrono);
int menuLose_loop(sfRenderWindow *window, double chrono);
int menuCharac_loop(sfRenderWindow *window);

#endif /* MENU_H_ */
