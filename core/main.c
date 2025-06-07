
/*
 * main.c
 *
 *  Created on: 30 jan. 2025
 *      Author: eliott n
 */

#ifndef MAIN_C_

#define MAIN_C_

#define _GNU_SOURCE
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
#include <sched.h>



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


sfMusic *create_music(char *filename) {       //UTILITER ??? AAAAAAAAAAAAAAAAAAAAAAA
	FILE* file = fopen(filename, "rb");
    if (!file) {
        perror("Failed to open file");

    }

    // Step 2: Get the file size
    fseek(file, 0, SEEK_END);
    size_t fileSize = ftell(file);
    rewind(file); // Go back to start

    // Step 3: Allocate memory and read file into it
    void* buffer = malloc(fileSize);
    if (!buffer) {
        fclose(file);
        fprintf(stderr, "Memory allocation failed\n");

    }

    fread(buffer, 1, fileSize, file);
    fclose(file);

    // Step 4: Create music from memory
    sfMusic* music = sfMusic_createFromMemory(buffer, fileSize);
    if (!music) {
        fprintf(stderr, "Failed to create music from memory\n");
        free(buffer); // Important: free memory if creation failed

    }
	return music;
}


int main() {
  sfRenderWindow *window = create_Window("V.1", 1000, 500);
  if (!window) return EXIT_FAILURE;

  GameState state = STATE_HOME;
  Level *plevel = NULL;
  unsigned int LEVEL=0;
  
  //Init music
    sfMusic * music=sfMusic_createFromFile("./resources/music/ROD.ogg");
    sfMusic_setVolume(music,20.0);
    sfMusic_setLoop(music, sfTrue);
    sfMusic_play(music);



    // Set affinity: bind thread to core 1





  while (state != STATE_EXIT && sfRenderWindow_isOpen(window)) {
      switch (state) {
          case STATE_HOME:
              state = home_loop(window);
              break;

          case STATE_MENU:
              state = menu_loop(window);
              if (state == STATE_LEVEL1) {
                LEVEL=0;
                state = STATE_MENUC;
              }
              if (state == STATE_LEVEL2) {
                LEVEL=1;
                state = STATE_MENUC;
              }
              if (state == STATE_LEVEL3) {
                LEVEL=2;
                state = STATE_MENUC;
              }
              break;

          case STATE_MENUC:
                state=menuCharac_loop(window);
              break;

          case STATE_GAME:
                if(plevel!=NULL){
                  free_level(plevel);
                }
                plevel = new_level(window, LEVEL);
                //plevel = new_level_default(window);
                if (!plevel) {
                  fprintf(stderr, "Erreur chargement niveau\n");
                  state = STATE_MENU;
                  break;
                }
                state = main_loop(plevel, 0);
              break;

          default:
              state = STATE_EXIT;
              break;
      }
  }
  if(plevel!=NULL){
    free_level(plevel);
  }
  sfMusic_destroy(music);


  destroy_Window(window);
  return 0;
}


#endif /* MAIN_C_ */
