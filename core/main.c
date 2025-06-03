
/*
 * main.c
 *
 *  Created on: 30 jan. 2025
 *      Author: eliott n
 */

#ifndef MAIN_C_

#define MAIN_C_

#include <stdio.h>
#include <stdlib.h>
#include <SFML/Graphics.h>
#include <SFML/System.h>

#include "Point.h"
#include "Hitbox.h"
#include "Map.h"
#include "../view/display.h"
#include "../view/menu.h"
#include "../control/Level.h"



/**
 * Main (launch our game).
 */

int main() {
  sfRenderWindow *window = create_Window("V.1", 1000, 500);
  if (!window) return EXIT_FAILURE;

  GameState state = STATE_HOME;
  Level *plevel = NULL;

  while (state != STATE_EXIT && sfRenderWindow_isOpen(window)) {
      switch (state) {
          case STATE_HOME:
              state = home_loop(window);
              break;

          case STATE_MENU:
              state = menu_loop(window);
              if (state == STATE_GAME) {
                  plevel = new_level_default(window);
                  if (!plevel) {
                      fprintf(stderr, "Erreur chargement niveau\n");
                      state = STATE_MENU;
                  }
              }
              break;

          case STATE_MENUC:
                state=menuCharac_loop(window);
              if (state == STATE_GAME) {
                    plevel = new_level_default(window);
              }
              if (!plevel) {
                  fprintf(stderr, "Erreur chargement niveau\n");
                  state = STATE_MENU;
              }
              break;

          case STATE_GAME:
                state = main_loop(plevel, 0);
                if (state != STATE_GAME) {
                    free_level(plevel);
                    plevel = NULL;
                }
              break;

          default:
              state = STATE_EXIT;
              break;
      }
  }

  free_level(plevel);
  destroy_Window(window);
  return 0;
}


#endif /* MAIN_C_ */
