#include <stdio.h>
#include <stdlib.h>
#include <SFML/Graphics.h>
#include <SFML/System.h>
#include "display.h"

int menu_loop(sfRenderWindow *fenetre,sfTexture **tabT,sfSprite **tabS,sfIntRect **tabR,int *nbtabT,int *nbtabS,int *nbtabR){
  printf("B\n");
  //Init texture Menubackg
  sfTexture *texMenubg=create_Texture("./resources/others/menubackg.png");
  /*if (texMenubg==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
    destroy_TabT(tabT,nbtabT);
    destroy_TabS(tabS,nbtabS);
    destroy_TabR(tabR,nbtabR);
    destroy_Window(fenetre);
    return 1;
  }*/
  add_TabT(tabT,texMenubg,nbtabT);
  printf("B\n");
  
  //Init sprite Menubackg
  sfSprite *sptMenubg=create_Sprite(texMenubg);
  /*if (sptMenubg==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
    destroy_TabT(tabT,nbtabT);
    destroy_TabS(tabS,nbtabS);
    destroy_TabR(tabR,nbtabR);
    destroy_Window(fenetre);
    return 1;
  }*/
  add_TabS(tabS,sptMenubg,nbtabS);

  //Init IntRect Menubackg
  sfIntRect *rectMenubg=create_IntRectangle((sfVector2f){0,0},406,256);
  add_TabR(tabR,rectMenubg,nbtabR);
  
  set_IntRectangle_To_Sprite(rectMenubg,sptMenubg);
  //Set sptMenubg in Fullscreen
  set_SpriteFullscreen(fenetre,sptMenubg);
  
  //Init texture btnStart
  sfTexture *texBtnStart=create_Texture("./resources/others/btnStart.png");
  /*if (texBtnStart==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
    destroy_TabT(tabT,nbtabT);
    destroy_TabS(tabS,nbtabS);
    destroy_TabR(tabR,nbtabR);
    destroy_Window(fenetre);
    return 1;
  }*/
  add_TabT(tabT,texBtnStart,nbtabT);

  //Init sprite btnStart
  sfSprite *sptBtnStart=create_Sprite(texBtnStart);
  /*if (sptBtnStart==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
    destroy_TabT(tabT,nbtabT);
    destroy_TabS(tabS,nbtabS);
    destroy_TabR(tabR,nbtabR);
    destroy_Window(fenetre);
    return 1;
  }*/
  add_TabS(tabS,sptBtnStart,nbtabS);
  
  //Init IntRect btnStart
  sfIntRect *rectBtnStart=create_IntRectangle((sfVector2f){50,53},694,209);
  add_TabR(tabR,rectBtnStart,nbtabR);
  
  set_IntRectangle_To_Sprite(rectBtnStart,sptBtnStart);
  //Set sptBtnStart
  sfSprite_setScale(sptBtnStart,(sfVector2f){0.3,0.3});
  //Set position sptBtnStart
  center_Sprite(fenetre, sptBtnStart);
  
  //Display fenetre
  display_Sprite2(sptMenubg,sptBtnStart,fenetre,sfBlack);
  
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
  return 0;
}
