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
#include "display.h"

/**
 * Main (launch our game).
 */
int main() {

	//Init pour fenêtre
  sfRenderWindow *fenetre = create_Window("V-1",1200,700);

  /*
  //Init une forme
  sfRectangleShape *rect=sfRectangleShape_create();
  sfRectangleShape_setSize(rect, (sfVector2f){5, 20});
  if(rect==NULL){
    fprintf(stderr,"Error : dimension rectangle couldn't do\n");
    sfRenderWindow_destroy(fenetre);
    return -1;
  }

  sfRectangleShape_setFillColor(rect, sfRed);
  sfRectangleShape_setPosition(rect, (sfVector2f){600, 350});
  */

  //Init pour image
  sfTexture *tex=create_Texture("persotest.png");
  sfSprite *spt=create_Sprite(tex,fenetre);
  sfIntRect *rect=create_IntRectangle((sfVector2f){159,45},53,45);
  set_IntRectangle_To_Sprite(rect,spt);
  set_Position_Sprite(spt,(sfVector2f){600,350});

    
  //Affichage fenetre
  display_Sprite(spt,fenetre,sfWhite);
    
  //Boucle pour décider quand fermer fenêtre
  while(sfRenderWindow_isOpen(fenetre)){
    sfEvent event;
    while(sfRenderWindow_pollEvent(fenetre, &event)){
      if(event.type==sfEvtClosed || event.key.code==sfKeyEscape){
        sfRenderWindow_close(fenetre);
      }
      if(event.key.code==sfKeyUp){
        set_IntRectangle_And_Sprite(rect,(sfVector2f){325,0},53,60,spt);
        move_Position_Sprite(spt,(sfVector2f){0,-20});
        display_Sprite(spt,fenetre,sfWhite);
      }
      if(event.key.code==sfKeyDown){
        set_IntRectangle_And_Sprite(rect,(sfVector2f){53,115},48,68,spt);
        move_Position_Sprite(spt,(sfVector2f){0,20});
        display_Sprite(spt,fenetre,sfWhite);
      }
      if(event.key.code==sfKeyLeft){
        set_IntRectangle_And_Sprite(rect,(sfVector2f){159,45},53,45,spt);
        reverse_Sprite(spt);
        move_Position_Sprite(spt,(sfVector2f){-20,0});
        display_Sprite(spt,fenetre,sfWhite);
        normal_Sprite(spt);
      }
      if(event.key.code==sfKeyRight){
        set_IntRectangle_And_Sprite(rect,(sfVector2f){159,45},53,45,spt);
        move_Position_Sprite(spt,(sfVector2f){20,0});
        display_Sprite(spt,fenetre,sfWhite);
      }
      if(event.mouseButton.button==sfMouseLeft){
        set_Position_Sprite(spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y});
        display_Sprite(spt,fenetre,sfWhite);
      }

      /*
      if(event.mouseButton.button==sfMouseLeft){
        sfRectangleShape_setPosition(rect, (sfVector2f){event.mouseButton.x, event.mouseButton.y});
        sfRenderWindow_clear(fenetre, sfBlack);
        sfRenderWindow_drawRectangleShape(fenetre,rect,NULL);
        sfRenderWindow_display(fenetre);
      }
      */
    }
  }
    
    
  //Free des pointeurs
  destroy_IntRectangle(rect);
  destroy_Texture(tex);
  destroy_Sprite(spt);
  destroy_Window(fenetre);
    
  return 0;
}


#endif /* MAIN_C_ */
