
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

  //Init pour fenêtre
  /*sfRenderWindow *fenetre = create_Window("V-1",1200,800);
  if (fenetre==NULL) {
    return 1;
  }
  //Init of Texture, Sprite and IntRect tabs
  sfTexture **tabT;
  sfSprite **tabS;
  sfIntRect **tabR;
  int nbtabT=0;
  int nbtabS=0;
  int nbtabR=0;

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
  
  //Init sprite background
  sfSprite *sptbg=create_Sprite(texbg);
  if (sptbg==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
    destroy_TabT(tabT,nbtabT);
    destroy_TabS(tabS,nbtabS);
    destroy_TabR(tabR,nbtabR);
    destroy_Window(fenetre);
    return 1;
  }
  add_TabS(tabS,sptbg,nbtabS);
  
  //Set background in Fullscreen
  set_SpriteFullscreen(fenetre,sptbg);
  
  //Init texture Menubackg
  sfTexture *texMenubg=create_Texture("./resources/others/menubackg.png");
  if (texMenubg==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
    destroy_TabT(tabT,nbtabT);
    destroy_TabS(tabS,nbtabS);
    destroy_TabR(tabR,nbtabR);
    destroy_Window(fenetre);
    return 1;
  }
  add_TabT(tabT,texMenubg,nbtabT);
  
  //Init sprite Menubackg
  sfSprite *sptMenubg=create_Sprite(texMenubg);
  if (sptMenubg==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
    destroy_TabT(tabT,nbtabT);
    destroy_TabS(tabS,nbtabS);
    destroy_TabR(tabR,nbtabR);
    destroy_Window(fenetre);
    return 1;
  }
  add_TabS(tabS,sptMenubg,nbtabS);
  
  //Init IntRect Menubackg
  sfIntRect *rectMenubg=create_IntRectangle((sfVector2f){0,0},406,256);
  add_TabR(tabR,rectMenubg,nbtabR);
  
  set_IntRectangle_To_Sprite(rectMenubg,sptMenubg);
  //Set sptMenubg in Fullscreen
  set_SpriteFullscreen(fenetre,sptMenubg);
  
  //Init texture btnStart
  sfTexture *texBtnStart=create_Texture("./resources/others/btnStart.png");
  if (texBtnStart==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
    destroy_TabT(tabT,nbtabT);
    destroy_TabS(tabS,nbtabS);
    destroy_TabR(tabR,nbtabR);
    destroy_Window(fenetre);
    return 1;
  }
  add_TabT(tabT,texBtnStart,nbtabT);
  
  //Init sprite btnStart
  sfSprite *sptBtnStart=create_Sprite(texBtnStart);
  if (sptBtnStart==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
   destroy_TabT(tabT,nbtabT);
    destroy_TabS(tabS,nbtabS);
    destroy_TabR(tabR,nbtabR);
    destroy_Window(fenetre);
    return 1;
  }
  add_TabS(tabS,sptBtnStart,nbtabS);
  
  //Init IntRect btnStart
  sfIntRect *rectBtnStart=create_IntRectangle((sfVector2f){50,53},694,209);
  add_TabR(tabR,rectBtnStart,nbtabR);
  
  set_IntRectangle_To_Sprite(rectBtnStart,sptBtnStart);
  //Set sptBtnStart
  sfSprite_setScale(sptBtnStart,(sfVector2f){0.3,0.3});
  //Set position sptBtnStart
  center_Sprite(fenetre, sptBtnStart);


  //Init others IntRect
  sfIntRect *rectRight2=create_IntRectangle((sfVector2f){159,45},53,45);
  add_TabR(tabR,rectRight2,nbtabR);
  
  sfIntRect *rectUp1=create_IntRectangle((sfVector2f){325,60},53,55);
  add_TabR(tabR,rectUp1,nbtabR);
  
  sfIntRect *rectUp2=create_IntRectangle((sfVector2f){325,0},53,60);
  add_TabR(tabR,rectUp2,nbtabR);
  
  sfIntRect *rectDown=create_IntRectangle((sfVector2f){53,115},48,68);
  add_TabR(tabR,rectDown,nbtabR);

    
  //Display fenetre
  display_Sprite2(sptMenubg,sptBtnStart,fenetre,sfBlack);

  if (rectRight1==NULL||rectUp1==NULL||rectDown==NULL || rectRight2==NULL||rectUp2==NULL) {
    destroy_TabT(tabT,nbtabT);
    destroy_TabS(tabS,nbtabS);
    destroy_TabR(tabR,nbtabR);
    destroy_Window(fenetre);
    return 1;
  }
  
  //A utiliser seulement pour définir une hitbox précise d'une image
  //test_hitbox(fenetre,sptBtnStart);
  
  
  //Boucle d'action Menu
  while(sfRenderWindow_isOpen(fenetre)){
    sfEvent event;
    int a = 0;
    while(sfRenderWindow_pollEvent(fenetre, &event)){
      if(event.type==sfEvtClosed || event.key.code==sfKeyEscape){
        sfRenderWindow_close(fenetre);
      }
      if(event.mouseButton.button==sfMouseLeft){
        if(inHitbox_Sprite(sptBtnStart,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
          sfSprite_setScale(sptBtnStart,(sfVector2f){0.4,0.4});
          center_Sprite(fenetre, sptBtnStart);
          display_Sprite2(sptMenubg,sptBtnStart,fenetre,sfBlack);
          sfSleep(sfMilliseconds(100));
          sfSprite_setScale(sptBtnStart,(sfVector2f){0.3,0.3});
          center_Sprite(fenetre, sptBtnStart);
          display_Sprite2(sptMenubg,sptBtnStart,fenetre,sfBlack);
          sfSleep(sfMilliseconds(100));
          a++;
          break;
        }
      }
    }
    if(a!=0){
      break;
    }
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


  //Free des pointeurs
  destroy_TabT(tabT,nbtabT);
  destroy_TabS(tabS,nbtabS);
  destroy_TabR(tabR,nbtabR);
  destroy_Window(fenetre);*/



    sfRenderWindow *window = create_Window("Window",1000,600);
    Map *m=load_map("./resources/levels/map1.txt", window);
    printf("A\n");
    
    //Init of Texture, Sprite and IntRect tabs
    sfTexture **tabT;
    sfSprite **tabS;
    sfIntRect **tabR;
    tabT=(sfTexture**)malloc(sizeof(sfTexture*)*20);
    tabS=(sfSprite**)malloc(sizeof(sfSprite*)*20);
    tabR=(sfIntRect**)malloc(sizeof(sfIntRect*)*20);
    int snbtabT=0;
    int snbtabS=0;
    int snbtabR=0;
    
    int *nbtabT=&snbtabT;
    int *nbtabS=&snbtabS;
    int *nbtabR=&snbtabR;
    
    menu_loop(window, tabT, tabS, tabR, nbtabT, nbtabS, nbtabR);

    while(sfRenderWindow_isOpen(window)){
        sfEvent event;
        while(sfRenderWindow_pollEvent(window, &event)){
            if(event.type==sfEvtClosed || event.key.code==sfKeyEscape){
                sfRenderWindow_close(window);
            }
            sfRenderWindow_clear(window,sfBlack);
            render_map(m,window);

            sfRenderWindow_display(window);
        }
    }

    print_map(m);
    
    //Free des pointeurs
  destroy_TabT(tabT,nbtabT);
  destroy_TabS(tabS,nbtabS);
  destroy_TabR(tabR,nbtabR);
  destroy_Window(window);

  /*Level* plevel=new_level_default();
  main_loop(plevel, 0);*/


    return 0;
}


#endif /* MAIN_C_ */
