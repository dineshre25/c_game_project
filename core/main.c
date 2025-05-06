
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
  //Init texture perso
  sfTexture *texPerso=create_Texture("./resources/others/persotest.png");
  if (texPerso==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
    destroy_Window(fenetre);
    return 1;
  }
  add_TabT(tabT,texPerso, nbtabT);

  //Init sprite perso
  sfSprite *sptPerso=create_Sprite(texPerso);
  if (sptPerso==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
    destroy_TabT(tabT, nbtabT);
    destroy_Window(fenetre);
    return 1;
  }
  add_TabS(tabS, sptPerso, nbtabS);

  //Init IntRect n°1
  sfIntRect *rectRight1=create_IntRectangle((sfVector2f){159,0},53,45);
  add_TabR(tabR,rectRight1,nbtabR);
  
  set_IntRectangle_To_Sprite(rectRight1,sptPerso);
  set_Position_Sprite(sptPerso,(sfVector2f){600,350});

  //Init texture background
  sfTexture *texbg=create_Texture("./resources/others/backg.png");
  if (texbg==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
    destroy_TabT(tabT,nbtabT);
    destroy_TabS(tabS,nbtabS);
    destroy_TabR(tabR,nbtabR);
    destroy_Window(fenetre);
    return 1;
  }
  add_TabT(tabT,texbg,nbtabT);
  

  //Init others IntRect
  sfIntRect *rectRight2=create_IntRectangle((sfVector2f){159,45},53,45);
  add_TabR(tabR,rectRight2,nbtabR);
  
  sfIntRect *rectUp1=create_IntRectangle((sfVector2f){325,60},53,55);
  add_TabR(tabR,rectUp1,nbtabR);
  
  sfIntRect *rectUp2=create_IntRectangle((sfVector2f){325,0},53,60);
  add_TabR(tabR,rectUp2,nbtabR);
  
  sfIntRect *rectDown=create_IntRectangle((sfVector2f){53,115},48,68);
  add_TabR(tabR,rectDown,nbtabR);

  if (rectRight1==NULL||rectUp1==NULL||rectDown==NULL || rectRight2==NULL||rectUp2==NULL) {
    destroy_TabT(tabT,nbtabT);
    destroy_TabS(tabS,nbtabS);
    destroy_TabR(tabR,nbtabR);
    destroy_Window(fenetre);
    return 1;
  }
  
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
              Button *btnPause = initButton("./resources/others/btn.png", (sfVector2f){265,163}, 207,90, (sfVector2f){0.5,0.5}, (sfVector2f){0,0});
              while (sfRenderWindow_isOpen(window) && state == STATE_GAME) {
                  sfEvent event;
                  while (sfRenderWindow_pollEvent(window, &event)) {
                      if (event.type == sfEvtClosed) {
                          sfRenderWindow_close(window);
                      }
                      if (inHitbox_Sprite(btnPause->spt, (sfVector2f){event.mouseButton.x, event.mouseButton.y})) {
                          state = menuPause_loop(window); // returns STATE_MENU, STATE_EXIT, etc.
                      }
                  }

                  sfRenderWindow_clear(window, sfWhite);
                  render_level(plevel);
                  sfRenderWindow_drawSprite(window, btnPause->spt, NULL);
                  sfRenderWindow_display(window);

                  main_loop(plevel, 0);
              }
              destroy_Button(btnPause);
              free_level(plevel);
              plevel = NULL;
              break;
          }

          default:
              state = STATE_EXIT;
              break;
      }
  }

  destroy_Window(window);
  return 0;
}


#endif /* MAIN_C_ */
