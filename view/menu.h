//
// Created by eii on 11/4/25.
//

#ifndef MENU_H_
#define MENU_H_

#include <SFML/Graphics.h>
#include "display.h"

typedef struct {
  sfTexture **tabT;
  sfSprite **tabS;
  sfIntRect **tabR;
  
  int *nbtabT;
  int *nbtabS;
  int *nbtabR;

}Menu;

Menu *initMenu();

void add_TabT(Menu *menu, sfTexture *texture);
void add_TabS(Menu *menu, sfSprite *sprite);
void add_TabR(Menu *menu, sfIntRect *rect);

void destroy_TabT(Menu *menu);
void destroy_TabS(Menu *menu);
void destroy_TabR(Menu *menu);

int menu_loop(sfRenderWindow *fenetre,Menu *menu);
#endif /* MAIN_C_ */
