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
#include "point.h"

/**
 * Main (launch our game).
 */
int main() {

	//Init pour fenêtre
    sfRenderWindow *fenetre = NULL;
    sfVideoMode mode = {1200, 700, 32};
    fenetre= sfRenderWindow_create(mode,"Première fenêtre",sfResize | sfClose,NULL);
    if(fenetre==NULL){
      fprintf(stderr,"Error : dimension window couldn't do\n");
      return -1;
    }
    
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
    
    /*
    //Init pour image
    sfTexture *tex=sfTexture_createFromFile("image.png",NULL);
    sfSprite *spt=sfSprite_create();
    sfSprite_setTexture(spt,tex,sfTrue);
    //sfTexture_destroy(tex);
     if(spt==NULL){
      fprintf(stderr,"Error : setting texture couldn't do\n");
      sfRectangleShape_destroy(rect);
      sfRenderWindow_destroy(fenetre);
      return -1;
    } 
    */
    
    //Affichage fenetre
    sfRenderWindow_clear(fenetre, sfWhite);
    sfRenderWindow_drawRectangleShape(fenetre,rect,NULL);
    sfRenderWindow_display(fenetre);
    
    //Boucle pour décider quand fermer fenêtre
    while(sfRenderWindow_isOpen(fenetre)){
      sfEvent event;
      while(sfRenderWindow_pollEvent(fenetre, &event)){
        if(event.type==sfEvtClosed || event.key.code==sfKeyEscape){
          sfRenderWindow_close(fenetre);
        }
        //Affichage de l'im
        /*if(event.key.code==sfKeyEnter){
          sfRenderWindow_clear(fenetre, sfWhite);
          sfRenderWindow_drawSprite(fenetre,spt,NULL);
          sfRenderWindow_display(fenetre);
        }*/
        if(event.key.code==sfKeyUp){
          sfRectangleShape_move(rect,(sfVector2f){0,-5});
          sfRenderWindow_clear(fenetre, sfWhite);
          sfRenderWindow_drawRectangleShape(fenetre,rect,NULL);
          sfRenderWindow_display(fenetre);
        }
        if(event.key.code==sfKeyDown){
          sfRectangleShape_move(rect,(sfVector2f){0,5});
          sfRenderWindow_clear(fenetre, sfWhite);
          sfRenderWindow_drawRectangleShape(fenetre,rect,NULL);
          sfRenderWindow_display(fenetre);
        }
        if(event.mouseButton.button==sfMouseLeft){
          sfRectangleShape_setPosition(rect, (sfVector2f){event.mouseButton.x, event.mouseButton.y});
          sfRenderWindow_clear(fenetre, sfWhite);
          sfRenderWindow_drawRectangleShape(fenetre,rect,NULL);
          sfRenderWindow_display(fenetre);
        }
      }
    }
    
    
    //Free des pointeurs
    sfRectangleShape_destroy(rect);
    //sfSprite_destroy(spt);
    sfRenderWindow_destroy(fenetre);
    
    return 0;
}


#endif /* MAIN_C_ */
