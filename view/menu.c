#include <stdio.h>
#include <stdlib.h>
#include <SFML/Graphics.h>
#include <SFML/System.h>
#include "display.h"
#include "menu.h"

#define NB_MAX_TAB 40

Menu *initMenu(){
  Menu *menu=(Menu*)malloc(sizeof(Menu));
  
  menu->tabT=(sfTexture**)malloc(sizeof(sfTexture*)*20);
  menu->tabS=(sfSprite**)malloc(sizeof(sfSprite*)*20);
  menu->tabR=(sfIntRect**)malloc(sizeof(sfIntRect*)*20);
  
  menu->nbtabT=(int*)malloc(sizeof(int));
  menu->nbtabS=(int*)malloc(sizeof(int));
  menu->nbtabR=(int*)malloc(sizeof(int));
  
  *(menu->nbtabT)=*(menu->nbtabS)=*(menu->nbtabR)=0;

  return menu;
}


/**
* @brief Add the texture in the Texture tab of the menu
*
* @param menu Struct which stocks the Texture tab
* @param texture Texture pointer which is stocked
*/
void add_TabT(Menu *menu, sfTexture *texture){
  if(*(menu->nbtabT)<NB_MAX_TAB){
    menu->tabT[(*(menu->nbtabT))]=texture;
    (*(menu->nbtabT))++;
  }else{
    fprintf(stderr,"Could not add a texture\n");
    return NULL;
  }
}

/**
* @brief Add the sprite in the Sprite tab of the menu
*
* @param menu Struct which stocks the Sprite tab
* @param sprite Sprite pointer which is stocked
*/
void add_TabS(Menu *menu, sfSprite *sprite){
  if(*(menu->nbtabS)<NB_MAX_TAB){
    menu->tabS[*(menu->nbtabS)]=sprite;
    (*(menu->nbtabS))++;
  }else{
    fprintf(stderr,"Could not add a sprite\n");
    return NULL;
  }
}

/**
* @brief Add the IntRect in the IntRect tab of the menu
*
* @param menu Struct which stocks the IntRect tab
* @param rect IntRect pointer which is stocked
*/
void add_TabR(Menu *menu, sfIntRect *rect){
  if(*(menu->nbtabR)<NB_MAX_TAB){
    menu->tabR[*(menu->nbtabR)]=rect;
    (*(menu->nbtabR))++;
  }else{
    fprintf(stderr,"Could not add a IntRect\n");
    return NULL;
  }
}

/**
* @brief Free the allocated memory of all the texture of the Texture tab of the menu
*
* @param menu Struct which stocks the Texture tab
*/
void destroy_TabT(Menu *menu){
  int i;
  for(i=0;i<*(menu->nbtabT);i++){
    destroy_Texture(menu->tabT[i]);
  }
}

/**
* @brief Free the allocated memory of all the sprite of the Sprite tab of the menu
*
* @param menu Struct which stocks the Sprite tab
*/
void destroy_TabS(Menu *menu){
  int i;
  for(i=0;i<*(menu->nbtabS);i++){
    destroy_Sprite(menu->tabS[i]);
  }
}

/**
* @brief Free the allocated memory of all the IntRect of the IntRect tab of the menu
*
* @param menu Struct which stocks the IntRect tab
*/
void destroy_TabR(Menu *menu){
  int i;
  for(i=0;i<*(menu->nbtabR);i++){
    destroy_IntRectangle(menu->tabR[i]);
  }
}



int menu_loop(sfRenderWindow *fenetre,Menu *menu){
  
  //Init texture Menubackg
  sfTexture *texMenubg=create_Texture("./resources/others/menubackg.png");
  if (texMenubg==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
    destroy_TabT(menu);
    destroy_TabS(menu);
    destroy_TabR(menu);
    destroy_Window(fenetre);
    return 1;
  }
  add_TabT(menu,texMenubg);
  
  //Init sprite Menubackg
  sfSprite *sptMenubg=create_Sprite(texMenubg);
  if (sptMenubg==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
    destroy_TabT(menu);
    destroy_TabS(menu);
    destroy_TabR(menu);
    destroy_Window(fenetre);
    return 1;
  }
  add_TabS(menu,sptMenubg);

  //Init IntRect Menubackg
  sfIntRect *rectMenubg=create_IntRectangle((sfVector2f){0,0},406,256);
  add_TabR(menu,rectMenubg);
  
  set_IntRectangle_To_Sprite(rectMenubg,sptMenubg);
  //Set sptMenubg in Fullscreen
  set_SpriteFullscreen(fenetre,sptMenubg);
  
  //Init texture btnStart
  sfTexture *texBtnStart=create_Texture("./resources/others/btnStart.png");
  if (texBtnStart==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
    destroy_TabT(menu);
    destroy_TabS(menu);
    destroy_TabR(menu);
    destroy_Window(fenetre);
    return 1;
  }
  add_TabT(menu,texBtnStart);

  //Init sprite btnStart
  sfSprite *sptBtnStart=create_Sprite(texBtnStart);
  if (sptBtnStart==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
    destroy_TabT(menu);
    destroy_TabS(menu);
    destroy_TabR(menu);
    destroy_Window(fenetre);
    return 1;
  }
  add_TabS(menu,sptBtnStart);
  
  //Init IntRect btnStart
  sfIntRect *rectBtnStart=create_IntRectangle((sfVector2f){50,53},694,209);
  add_TabR(menu,rectBtnStart);
  
  set_IntRectangle_To_Sprite(rectBtnStart,sptBtnStart);
  //Set sptBtnStart
  sfSprite_setScale(sptBtnStart,(sfVector2f){0.3,0.3});
  //Set position sptBtnStart
  center_Sprite(fenetre, sptBtnStart);
  
  
  //Init texture btnLevel
  sfTexture *texBtnLevel=create_Texture("./resources/others/btnLevel.png");
  if (texBtnLevel==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
    destroy_TabT(menu);
    destroy_TabS(menu);
    destroy_TabR(menu);
    destroy_Window(fenetre);
    return 1;
  }
  add_TabT(menu,texBtnLevel);

  //Init sprite btnLevel
  sfSprite *sptBtnLevel=create_Sprite(texBtnLevel);
  if (sptBtnLevel==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
    destroy_TabT(menu);
    destroy_TabS(menu);
    destroy_TabR(menu);
    destroy_Window(fenetre);
    return 1;
  }
  add_TabS(menu,sptBtnLevel);
  
  //Init IntRect btnStart
  sfIntRect *rectBtnLevel=create_IntRectangle((sfVector2f){31,48},348,290);
  add_TabR(menu,rectBtnLevel);
  
  set_IntRectangle_To_Sprite(rectBtnLevel,sptBtnLevel);
  //Set sptBtnLevel
  sfSprite_setScale(sptBtnLevel,(sfVector2f){0.6,0.6});
  //Set position sptBtnLevel
  center_Sprite(fenetre, sptBtnLevel);
  
  //A utiliser seulement pour définir une hitbox précise d'une image
  //test_hitbox(fenetre,sptBtnLevel);
  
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
  
  //Display Menu Level
  display_Sprite2(sptMenubg,sptBtnLevel,fenetre,sfBlack);
  
  //Boucle d'action Menu Level
  while(sfRenderWindow_isOpen(fenetre)){
    sfEvent event;
    int a = 0;
    while(sfRenderWindow_pollEvent(fenetre, &event)){
      if(event.type==sfEvtClosed || event.key.code==sfKeyEscape){
        sfRenderWindow_close(fenetre);
      }
      if(event.mouseButton.button==sfMouseLeft){
        if(inHitbox_Sprite(sptBtnLevel,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
          sfSprite_setScale(sptBtnLevel,(sfVector2f){0.4,0.4});
          center_Sprite(fenetre, sptBtnLevel);
          display_Sprite2(sptMenubg,sptBtnLevel,fenetre,sfBlack);
          sfSleep(sfMilliseconds(100));
          sfSprite_setScale(sptBtnLevel,(sfVector2f){0.3,0.3});
          center_Sprite(fenetre, sptBtnLevel);
          display_Sprite2(sptMenubg,sptBtnLevel,fenetre,sfBlack);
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
