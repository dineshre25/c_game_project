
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
#include <pthread.h>


/*
/**
 * Main (launch our game).
 */
void* music_thread(void* arg) {
    sfMusic* music = (sfMusic*)arg;
	sfMusic_setVolume(music,20.0);
    sfMusic_setLoop(music, sfTrue);
    sfMusic_play(music);

    // Thread exits when music is stopped externally
    while (sfMusic_getStatus(music) == sfPlaying || sfMusic_getStatus(music) == sfPaused) {
        sfSleep((sfTime){.microseconds = 100000}); // Sleep 0.1 sec
    }

    return NULL;
}

int main() {
  sfRenderWindow *window = create_Window("V.1", 1000, 600);
  if (!window) return EXIT_FAILURE;

  GameState state = STATE_HOME;
  Level *plevel = NULL;
  
  //Init music

    sfMusic *music=sfMusic_createFromFile("./resources/sounds/ROD.ogg");

	// Launch music in a separate thread
	pthread_t thread_m;
	if (pthread_create(&thread_m, NULL, music_thread, (void*)music) != 0) {
        fprintf(stderr, "Failed to create music thread\n");
    	pthread_join(thread_m, NULL);
    }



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
  sfMusic_destroy(music);
  pthread_join(thread_m, NULL);

  destroy_Window(window);
  return 0;
}


#endif /* MAIN_C_ */
