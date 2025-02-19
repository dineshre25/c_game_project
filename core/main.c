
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
#include "../view/display.h"

/**
 * Main (launch our game).
 */
int main() {

	//Init pour fenêtre
  sfRenderWindow *fenetre = create_Window("V-1",1200,700);
  if (fenetre==NULL) {
    return 1;
  }
  display_sizeWindow(fenetre);

  //Init pour image
  sfTexture *tex=create_Texture("./resources/others/persotest.png");
  if (tex==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
    destroy_Window(fenetre);
    return 1;
  }

  sfSprite *spt=create_Sprite(tex);
  if (spt==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
    destroy_Texture(tex);
    destroy_Window(fenetre);
    return 1;
  }

  sfIntRect *rectRight1=create_IntRectangle((sfVector2f){159,0},53,45);
  set_IntRectangle_To_Sprite(rectRight1,spt);
  set_Position_Sprite(spt,(sfVector2f){600,350});

  //Init background
  sfTexture *texbg=create_Texture("./resources/others/backg.png");
  if (texbg==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
    destroy_Window(fenetre);
    return 1;
  }
  sfSprite *sptbg=create_Sprite(texbg);
  if (sptbg==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
    destroy_Texture(tex);
    destroy_Window(fenetre);
    return 1;
  }
  set_Position_Sprite(sptbg,(sfVector2f){100,80});
  sfSprite_setScale(sptbg,(sfVector2f){1,1});


  //Init other images
  sfIntRect *rectRight2=create_IntRectangle((sfVector2f){159,45},53,45);
  sfIntRect *rectUp1=create_IntRectangle((sfVector2f){325,60},53,55);
  sfIntRect *rectUp2=create_IntRectangle((sfVector2f){325,0},53,60);
  sfIntRect *rectDown=create_IntRectangle((sfVector2f){53,115},48,68);


    
  //Affichage fenetre
  display_Sprite2(sptbg,spt,fenetre,sfBlack);

  if (rectRight1==NULL||rectUp1==NULL||rectDown==NULL || rectRight2==NULL||rectUp2==NULL) {
    destroy_IntRectangle(rectRight1);
    destroy_IntRectangle(rectRight2);
    destroy_IntRectangle(rectUp1);
    destroy_IntRectangle(rectUp2);
    destroy_IntRectangle(rectDown);
    destroy_Texture(tex);
    destroy_Sprite(spt);
    destroy_Texture(texbg);
    destroy_Sprite(sptbg);
    destroy_Window(fenetre);
    return 1;
  }
    
  //Boucle pour décider quand fermer fenêtre
  while(sfRenderWindow_isOpen(fenetre)){
    sfEvent event;
    while(sfRenderWindow_pollEvent(fenetre, &event)){
      if(event.type==sfEvtClosed || event.key.code==sfKeyEscape){
        sfRenderWindow_close(fenetre);
      }

      if(event.type==sfEvtKeyPressed && event.key.code==sfKeyUp){
        set_IntRectangle_To_Sprite(rectUp1,spt);
        move_Position_Sprite(spt,(sfVector2f){0,-5});
        display_Sprite2(sptbg,spt,fenetre,sfBlack);
        sfSleep(sfMilliseconds(10));
        set_IntRectangle_To_Sprite(rectUp2,spt);
        move_Position_Sprite(spt,(sfVector2f){0,-5});
        display_Sprite2(sptbg,spt,fenetre,sfBlack);
        sfSleep(sfMilliseconds(10));
      }
      if(event.key.code==sfKeyDown){
        set_IntRectangle_To_Sprite(rectDown,spt);
        move_Position_Sprite(spt,(sfVector2f){0,10});
        display_Sprite2(sptbg,spt,fenetre,sfBlack);
      }

      if(event.key.code==sfKeyLeft){
        set_IntRectangle_And_Sprite(rectRight2,(sfVector2f){159,45},53,45,spt);
        reverse_Sprite(spt);
        move_Position_Sprite(spt,(sfVector2f){-5,0});
        display_Sprite2(sptbg,spt,fenetre,sfBlack);
        sfSleep(sfMilliseconds(10));
        set_IntRectangle_To_Sprite(rectRight1,spt);
        move_Position_Sprite(spt,(sfVector2f){-5,0});
        display_Sprite2(sptbg,spt,fenetre,sfBlack);
        sfSleep(sfMilliseconds(10));
        normal_Sprite(spt);
      }
      if(event.key.code==sfKeyRight){
        set_IntRectangle_And_Sprite(rectRight2,(sfVector2f){159,45},53,45,spt);
        move_Position_Sprite(spt,(sfVector2f){5,0});
        display_Sprite2(sptbg,spt,fenetre,sfBlack);
        sfSleep(sfMilliseconds(10));
        set_IntRectangle_To_Sprite(rectRight1,spt);
        move_Position_Sprite(spt,(sfVector2f){5,0});
        display_Sprite2(sptbg,spt,fenetre,sfBlack);
        sfSleep(sfMilliseconds(10));
      }
      if(event.mouseButton.button==sfMouseLeft){
        set_Position_Sprite(spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y});
        display_Sprite2(sptbg,spt,fenetre,sfBlack);
      }

      if (event.type==sfEvtKeyReleased) {
        sfSleep(sfMilliseconds(50));
        set_IntRectangle_To_Sprite(rectRight1,spt);
        display_Sprite2(sptbg,spt,fenetre,sfBlack);
      }
    }
  }

  //Free des pointeurs
  destroy_IntRectangle(rectRight1);
  destroy_IntRectangle(rectRight2);
  destroy_IntRectangle(rectUp1);
  destroy_IntRectangle(rectUp2);
  destroy_IntRectangle(rectDown);
  destroy_Texture(tex);
  destroy_Sprite(spt);
  destroy_Texture(texbg);
  destroy_Sprite(sptbg);
  destroy_Window(fenetre);
    
  return 0;
}


#endif /* MAIN_C_ */
