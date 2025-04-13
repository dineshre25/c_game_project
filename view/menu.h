//
// Created by eii on 11/4/25.
//

#ifndef MENU_H_
#define MENU_H_

#include <SFML/Graphics.h>
#include "display.h"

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
  Backg *backg;
  Button *btnMenu;
  Button *btnPlay;
}MenuPause;

typedef struct {
  Backg *backg;
  Button *btnTryAgain;
  Button *btnMenu;
}MenuDeath;


Home *initHome(Backg *backg, Button *btnStart, Button *btnExit);
Menu *initMenu();
Backg *initBackg(sfRenderWindow *window, char *path, sfVector2f posInImage, int width, int height);
Backg *initBackgScale(sfRenderWindow *window, char *path, sfVector2f posInImage, int width, int height, sfVector2f scale);
Button *initButton(char *path, sfVector2f posInImage, int width, int height, sfVector2f scale, sfVector2f posInWindow);

void destroy_Home(Home *home);
void destroy_Backg(Backg *bg);
void destroy_Button(Button *btn);

void add_TabT(Menu *menu, sfTexture *texture);
void add_TabS(Menu *menu, sfSprite *sprite);
void add_TabR(Menu *menu, sfIntRect *rect);

void destroy_TabT(Menu *menu);
void destroy_TabS(Menu *menu);
void destroy_TabR(Menu *menu);

void pressButton(sfRenderWindow *window,Home *home, sfSprite *sprite, sfVector2f scale);

int menu_loop(sfRenderWindow *fenetre);
#endif /* MAIN_C_ */
