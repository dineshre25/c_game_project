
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
#include <time.h>
#include <SFML/Graphics.h>
#include <SFML/System.h>

#include "Point.h"
#include "Hitbox.h"
#include "Map.h"
#include "Animation.h"
#include "Character.h"
#include "../view/display.h"
#include "../control/Level.h"

#define NB_MAX_TAB 40


/**
 * Main (launch our game).
 */
int main() {

    Level * lev=new_level_default();

    /*//Init pour fenêtre
    sfRenderWindow *lev->pwindow = create_Window("V0",800,500);
    if (lev->pwindow==NULL) {
      return 1;
    }*/

    sfTexture *tabT[NB_MAX_TAB];
    int nbTabT =0;

    //Init texture perso
    sfTexture *texPerso=sfTexture_createFromFile("./resources/others/persotest.png",NULL);
    if (texPerso==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
      free_level(lev);
      return 1;
    }
    nbTabT=add_TabT(tabT, texPerso, nbTabT);


    sfSprite *tabS[NB_MAX_TAB];
    int nbTabS =0;

    //Init sprite perso
    sfSprite *sptPerso=create_Sprite(texPerso);
    if (sptPerso==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
      destroy_TabT(tabT,nbTabT);
      free_level(lev);
      return 1;
    }
    nbTabS=add_TabS(tabS, sptPerso, nbTabS);

    sfIntRect *tabR[NB_MAX_TAB];
    int nbTabR =0;
    //Init IntRect n°1
    sfIntRect *rectRight1=create_IntRectangle((sfVector2f){159,0},53,45);
    nbTabR=add_TabR(tabR,rectRight1,nbTabR);
    set_IntRectangle_To_Sprite(rectRight1,sptPerso);
    set_Position_Sprite(sptPerso,(sfVector2f){600,350});

    //Init texture background
    //sfTexture *texbg=create_Texture("./resources/others/backg.png");
    sfTexture *texbg=create_Texture(lev->filename_bkgrd);
    if (texbg==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
      destroy_TabT(tabT,nbTabT);
      destroy_TabS(tabS,nbTabS);
      destroy_TabR(tabR,nbTabR);
      free_level(lev);
      return 1;
    }
    nbTabT=add_TabT(tabT,texbg,nbTabT);

    //Init sprite background
    sfSprite *sptbg=create_Sprite(texbg);
    if (sptbg==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
      destroy_TabT(tabT,nbTabT);
      destroy_TabS(tabS,nbTabS);
      destroy_TabR(tabR,nbTabR);
      free_level(lev);
      return 1;
    }
    nbTabS=add_TabS(tabS,sptbg,nbTabS);

    //Set background in Fullscreen
    set_SpriteFullscreen(lev->pwindow,sptbg);

    //Init texture Menubackg
    sfTexture *texMenubg=create_Texture("./resources/others/menubackg.png");
    if (texMenubg==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
      destroy_TabT(tabT,nbTabT);
      destroy_TabS(tabS,nbTabS);
      destroy_TabR(tabR,nbTabR);
      free_level(lev);
      return 1;
    }
    nbTabT=add_TabT(tabT,texMenubg,nbTabT);

    //Init sprite Menubackg
    sfSprite *sptMenubg=create_Sprite(texMenubg);
    if (sptMenubg==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
      destroy_TabT(tabT,nbTabT);
      destroy_TabS(tabS,nbTabS);
      destroy_TabR(tabR,nbTabR);
      free_level(lev);
      return 1;
    }
    nbTabS=add_TabS(tabS,sptbg,nbTabS);

    //Init IntRect Menubackg
    sfIntRect *rectMenubg=create_IntRectangle((sfVector2f){0,0},406,256);
    nbTabR=add_TabR(tabR,rectMenubg,nbTabR);
    set_IntRectangle_To_Sprite(rectMenubg,sptMenubg);
    //Set sptMenubg in Fullscreen
    set_SpriteFullscreen(lev->pwindow,sptMenubg);

    //Init texture btnStart
    sfTexture *texBtnStart=create_Texture("./resources/others/btnStart.png");
    if (texBtnStart==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
      destroy_TabT(tabT,nbTabT);
      destroy_TabS(tabS,nbTabS);
      destroy_TabR(tabR,nbTabR);
      free_level(lev);
      return 1;
    }
    nbTabT=add_TabT(tabT,texBtnStart,nbTabT);

    //Init sprite btnStart
    sfSprite *sptBtnStart=create_Sprite(texBtnStart);
    if (sptBtnStart==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
      destroy_TabT(tabT,nbTabT);
      destroy_TabS(tabS,nbTabS);
      destroy_TabR(tabR,nbTabR);
      free_level(lev);
      return 1;
    }
    nbTabS=add_TabS(tabS,sptBtnStart,nbTabS);

    //Init IntRect btnStart
    sfIntRect *rectBtnStart=create_IntRectangle((sfVector2f){50,53},694,209);
    nbTabR=add_TabR(tabR,rectBtnStart,nbTabR);
    set_IntRectangle_To_Sprite(rectBtnStart,sptBtnStart);
    //Set sptBtnStart
    sfSprite_setScale(sptBtnStart,(sfVector2f){0.3,0.3});
    //Set position sptBtnStart
    center_Sprite(lev->pwindow, sptBtnStart);


    //Init others IntRect
    sfIntRect *rectRight2=create_IntRectangle((sfVector2f){159,45},53,45);
    nbTabR=add_TabR(tabR,rectRight2,nbTabR);
    sfIntRect *rectUp1=create_IntRectangle((sfVector2f){325,60},53,55);
    nbTabR=add_TabR(tabR,rectUp1,nbTabR);
    sfIntRect *rectUp2=create_IntRectangle((sfVector2f){325,0},53,60);
    nbTabR=add_TabR(tabR,rectUp2,nbTabR);
    sfIntRect *rectDown=create_IntRectangle((sfVector2f){53,115},48,68);
    nbTabR=add_TabR(tabR,rectDown,nbTabR);


    //Display lev->pwindow
    display_Sprite2(sptMenubg,sptBtnStart,lev->pwindow,sfBlack);

    if (rectRight1==NULL||rectUp1==NULL||rectDown==NULL || rectRight2==NULL||rectUp2==NULL) {
      destroy_TabT(tabT,nbTabT);
      destroy_TabS(tabS,nbTabS);
      destroy_TabR(tabR,nbTabR);
      free_level(lev);
      return 1;
    }

    //A utiliser seulement pour définir une hitbox précise d'une image
    //test_hitbox(lev->pwindow,sptBtnStart);


    //Boucle d'action Menu
    while(sfRenderWindow_isOpen(lev->pwindow)){
      sfEvent event;
      int a = 0;
      while(sfRenderWindow_pollEvent(lev->pwindow, &event)){
        if(event.type==sfEvtClosed || event.key.code==sfKeyEscape){
          sfRenderWindow_close(lev->pwindow);
        }
        if(event.mouseButton.button==sfMouseLeft){
          if(inHitbox_Sprite(sptBtnStart,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
            sfSprite_setScale(sptBtnStart,(sfVector2f){0.4,0.4});
            center_Sprite(lev->pwindow, sptBtnStart);
            display_Sprite2(sptMenubg,sptBtnStart,lev->pwindow,sfBlack);
            sfSleep(sfMilliseconds(100));
            sfSprite_setScale(sptBtnStart,(sfVector2f){0.3,0.3});
            center_Sprite(lev->pwindow, sptBtnStart);
            display_Sprite2(sptMenubg,sptBtnStart,lev->pwindow,sfBlack);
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

    //Init Map

    sfRenderWindow_clear(lev->pwindow,sfWhite);
    render_map(lev->pmap,lev->pwindow);
    sfRenderWindow_display(lev->pwindow);

    //Boucle d'action Jeu
    while(sfRenderWindow_isOpen(lev->pwindow)){
      sfEvent event;
      while(sfRenderWindow_pollEvent(lev->pwindow, &event)){
        if(event.type==sfEvtClosed || event.key.code==sfKeyEscape){
          sfRenderWindow_close(lev->pwindow);
        }
        if(event.type==sfEvtKeyPressed && event.key.code==sfKeyUp){
          set_IntRectangle_To_Sprite(rectUp1,sptPerso);
          move_Position_Sprite(sptPerso,(sfVector2f){0,-5});
          sfRenderWindow_clear(lev->pwindow,sfWhite);
          render_map(lev->pmap,lev->pwindow);
          display_Spritenoclear(sptPerso,lev->pwindow);
          sfSleep(sfMilliseconds(10));
          set_IntRectangle_To_Sprite(rectUp2,sptPerso);
          move_Position_Sprite(sptPerso,(sfVector2f){0,-5});
          sfRenderWindow_clear(lev->pwindow,sfWhite);
          render_map(lev->pmap,lev->pwindow);
          display_Spritenoclear(sptPerso,lev->pwindow);
          sfSleep(sfMilliseconds(10));
        }
        if(event.key.code==sfKeyDown){
          set_IntRectangle_To_Sprite(rectDown,sptPerso);
          move_Position_Sprite(sptPerso,(sfVector2f){0,10});
          sfRenderWindow_clear(lev->pwindow,sfWhite);
          render_map(lev->pmap,lev->pwindow);
          display_Spritenoclear(sptPerso,lev->pwindow);
        }

        if(event.key.code==sfKeyLeft){
          set_IntRectangle_And_Sprite(rectRight2,(sfVector2f){159,45},53,45,sptPerso);
          reverse_Sprite(sptPerso);
          move_Position_Sprite(sptPerso,(sfVector2f){-5,0});
          sfRenderWindow_clear(lev->pwindow,sfWhite);
          render_map(lev->pmap,lev->pwindow);
          display_Spritenoclear(sptPerso,lev->pwindow);
          sfSleep(sfMilliseconds(10));
          set_IntRectangle_To_Sprite(rectRight1,sptPerso);
          move_Position_Sprite(sptPerso,(sfVector2f){-5,0});
          sfRenderWindow_clear(lev->pwindow,sfWhite);
          render_map(lev->pmap,lev->pwindow);
          display_Spritenoclear(sptPerso,lev->pwindow);
          sfSleep(sfMilliseconds(10));
          normal_Sprite(sptPerso);
        }
        if(event.key.code==sfKeyRight){
          set_IntRectangle_And_Sprite(rectRight2,(sfVector2f){159,45},53,45,sptPerso);
          move_Position_Sprite(sptPerso,(sfVector2f){5,0});
          sfRenderWindow_clear(lev->pwindow,sfWhite);
          render_map(lev->pmap,lev->pwindow);
          display_Spritenoclear(sptPerso,lev->pwindow);
          sfSleep(sfMilliseconds(10));
          set_IntRectangle_To_Sprite(rectRight1,sptPerso);
          move_Position_Sprite(sptPerso,(sfVector2f){5,0});
          sfRenderWindow_clear(lev->pwindow,sfWhite);
          render_map(lev->pmap,lev->pwindow);
          display_Spritenoclear(sptPerso,lev->pwindow);
          sfSleep(sfMilliseconds(10));
        }
        if(event.mouseButton.button==sfMouseLeft){
          set_Position_Sprite(sptPerso,(sfVector2f){event.mouseButton.x, event.mouseButton.y});
          sfRenderWindow_clear(lev->pwindow,sfWhite);
          render_map(lev->pmap,lev->pwindow);
          display_Spritenoclear(sptPerso,lev->pwindow);
        }

        if (event.type==sfEvtKeyReleased) {
          sfSleep(sfMilliseconds(50));
          set_IntRectangle_To_Sprite(rectRight1,sptPerso);
          sfRenderWindow_clear(lev->pwindow,sfWhite);
          render_map(lev->pmap,lev->pwindow);
          display_Spritenoclear(sptPerso,lev->pwindow);
        }
      }

    }


    //Free des pointeurs
    print_map(lev->pmap);
    free_level(lev);

    destroy_TabT(tabT,nbTabT);
    destroy_TabS(tabS,nbTabS);
    destroy_TabR(tabR,nbTabR);

    /*int map_size;
    Map *m= load_map("resources/levels/map1.txt",&map_size);
    print_map(m);
    free_map(m);*/

    /*sfVideoMode mode = {800,500,32};
    sfRenderWindow *lev->pwindow = sfRenderWindow_create(mode,"V-1",sfDefaultStyle,NULL);
    Map *m= load_map("resources/levels/map1.txt");


    while(sfRenderWindow_isOpen(lev->pwindow)){
      sfEvent event;
      sfRenderWindow_clear(lev->pwindow,sfWhite);

      while(sfRenderWindow_pollEvent(lev->pwindow, &event)){
        if(event.type==sfEvtClosed || event.key.code==sfKeyEscape){
          sfRenderWindow_close(lev->pwindow);
        }
      }
      render_map(m,lev->pwindow);

      sfRenderWindow_display(lev->pwindow);
    }


    print_map(m);
    free_map(m);*/




    return 0;
}


#endif /* MAIN_C_ */
