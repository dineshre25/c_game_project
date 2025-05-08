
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

/*
/**
 * Main (launch our game).
 */
//int main() {
  /*
  //Boucle d'action Jeu
  while(sfRenderWindow_isOpen(fenetre)){
    sfEvent event;
    while(sfRenderWindow_pollEvent(fenetre, &event)){
      if(event.type==sfEvtClosed || event.key.code==sfKeyEscape){
        sfRenderWindow_close(fenetre);
      }
      if(event.type==sfEvtKeyPressed && event.key.code==sfKeyUp){
        set_IntRectangle_To_Sprite(rectUp1,sptPerso);
        move_Position_Sprite(sptPerso,(sfVector2f){0,-5});
        display_Sprite2(sptbg,sptPerso,fenetre,sfBlack);
        sfSleep(sfMilliseconds(10));
        set_IntRectangle_To_Sprite(rectUp2,sptPerso);
        move_Position_Sprite(sptPerso,(sfVector2f){0,-5});
        display_Sprite2(sptbg,sptPerso,fenetre,sfBlack);
        sfSleep(sfMilliseconds(10));
      }
      if(event.key.code==sfKeyDown){
        set_IntRectangle_To_Sprite(rectDown,sptPerso);
        move_Position_Sprite(sptPerso,(sfVector2f){0,10});
        display_Sprite2(sptbg,sptPerso,fenetre,sfBlack);
      }

      if(event.key.code==sfKeyLeft){
        set_IntRectangle_And_Sprite(rectRight2,(sfVector2f){159,45},53,45,sptPerso);
        reverse_Sprite(sptPerso);
        move_Position_Sprite(sptPerso,(sfVector2f){-5,0});
        display_Sprite2(sptbg,sptPerso,fenetre,sfBlack);
        sfSleep(sfMilliseconds(10));
        set_IntRectangle_To_Sprite(rectRight1,sptPerso);
        move_Position_Sprite(sptPerso,(sfVector2f){-5,0});
        display_Sprite2(sptbg,sptPerso,fenetre,sfBlack);
        sfSleep(sfMilliseconds(10));
        normal_Sprite(sptPerso);
      }
      if(event.key.code==sfKeyRight){
        set_IntRectangle_And_Sprite(rectRight2,(sfVector2f){159,45},53,45,sptPerso);
        move_Position_Sprite(sptPerso,(sfVector2f){5,0});
        display_Sprite2(sptbg,sptPerso,fenetre,sfBlack);
        sfSleep(sfMilliseconds(10));
        set_IntRectangle_To_Sprite(rectRight1,sptPerso);
        move_Position_Sprite(sptPerso,(sfVector2f){5,0});
        display_Sprite2(sptbg,sptPerso,fenetre,sfBlack);
        sfSleep(sfMilliseconds(10));
      }
      if(event.mouseButton.button==sfMouseLeft){
        set_Position_Sprite(sptPerso,(sfVector2f){event.mouseButton.x, event.mouseButton.y});
        display_Sprite2(sptbg,sptPerso,fenetre,sfBlack);
      }

      if (event.type==sfEvtKeyReleased) {
        sfSleep(sfMilliseconds(50));
        set_IntRectangle_To_Sprite(rectRight1,sptPerso);
        display_Sprite2(sptbg,sptPerso,fenetre,sfBlack);
      }
    }
  }
  */

  /*
    sfRenderWindow *window = create_Window("V.1",1000,600);
    
    Level* plevel=new_level_default(window);
    //print_map(plevel->pmap);
    
    
    while(1){
      //Launch the game
      int index=0;
      while(1){
        //Launch Home loop
        index=home_loop(window);
        if(index==3){
          break;
        }
        //sfRenderWindow_close(window);
        //Launch Menu loop
        index=menu_loop(window);
        if(index>=2){
          break;
        }
        
        //Launch game_loop
        Button *btnPause=initButton("./resources/others/btn.png",(sfVector2f){265,163},207,90, (sfVector2f){0.5,0.5}, (sfVector2f){0,0});
        while(sfRenderWindow_isOpen(window)){
            sfEvent event;
            while(sfRenderWindow_pollEvent(window, &event)){
                if(event.type==sfEvtClosed || event.key.code==sfKeyEscape){
                    sfRenderWindow_close(window);
                }
                if(inHitbox_Sprite(btnPause->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
                  index=menuPause_loop(window);
                  if(index>=2){
                    break;
                  }
                }
                sfRenderWindow_clear(window,sfWhite);
                render_level(plevel);
                sfRenderWindow_drawSprite(window, btnPause->spt, NULL);

                sfRenderWindow_display(window);
            }
            //sfRenderWindow_close(window);
            //Launch Menu loop
            index=menu_loop(window);
            if(index>=2){
                break;
            }

            //Launch game_loop
            Button *btnPause=initButton("./resources/others/btn.png",(sfVector2f){265,163},207,90, (sfVector2f){0.5,0.5}, (sfVector2f){0,0});
            while(sfRenderWindow_isOpen(window)){
                sfEvent event;
                while(sfRenderWindow_pollEvent(window, &event)){
                    if(event.type==sfEvtClosed || event.key.code==sfKeyEscape){
                        sfRenderWindow_close(window);
                    }
                    if(inHitbox_Sprite(btnPause->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
                        index=menuPause_loop(window);
                        if(index>=2){
                            break;
                        }
                    }
                    sfRenderWindow_clear(window,sfWhite);

                    render_map(plevel->pmap,window);
                    sfRenderWindow_drawSprite(window, btnPause->spt, NULL);

                    sfRenderWindow_display(window);

                    main_loop(plevel, 0);
                }
                if(index>=2){
                    break;
                }
            }
            //Free des pointeurs
            free_level(plevel);
            destroy_Button(btnPause);
            if(index>=2){
                break;
            }
        }
        if(index==3){
            break;
        }
    }
    
    destroy_Window(window);
    
    //main_loop(plevel, 0);
  }

    return 0;
}
*/


int main() {
  sfRenderWindow *window = create_Window("V.1", 1000, 600);
  if (!window) return EXIT_FAILURE;

  GameState state = STATE_HOME;
  Level *plevel = NULL;

  while (state != STATE_EXIT && sfRenderWindow_isOpen(window)) {
      switch (state) {
          case STATE_HOME:
              state = home_loop(window); // return STATE_MENU, STATE_EXIT, etc.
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

          case STATE_GAME: {

              state = main_loop(plevel, 0);
              break;
          }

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
