#include <stdio.h>
#include <stdlib.h>
#include <SFML/Graphics.h>
#include <SFML/System.h>
#include "display.h"
#include "menu.h"

#define NB_MAX_TAB 40

Home *initHome(Backg *backg, Button *btnStart, Button *btnExit){
  Home *home=(Home*)malloc(sizeof(Home));
  
  home->backg=backg;
  home->btnStart=btnStart;
  home->btnExit=btnExit;

  return home;
}

/*
Menu *initMenu(){
  Menu *menu=(Menu*)malloc(sizeof(Menu));
  
  menu->tabT=(sfTexture**)malloc(sizeof(sfTexture*)*20);
  menu->tabS=(sfSprite**)malloc(sizeof(sfSprite*)*20);
  menu->tabR=(sfIntRect**)malloc(sizeof(sfIntRect*)*20);
  
  menu->nbtabT=(int*)malloc(sizeof(int));
  menu->nbtabS=(int*)Menumalloc(sizeof(int));
  menu->nbtabR=(int*)malloc(sizeof(int));
  
  *(menu->nbtabT)=*(menu->nbtabS)=*(menu->nbtabR)=0;

  return menu;
}
*/

Backg *initBackg(sfRenderWindow *window, char *path, sfVector2f posInImage, int width, int height){
  Backg *bg=(Backg*)malloc(sizeof(Backg));
  bg->tex=create_Texture(path);
  bg->spt=create_Sprite(bg->tex);
  
  if(width==0 || height==0){
    bg->rect=NULL;
    sfVector2u vsize=get_sizeTexture(bg->tex);
    bg->rect=create_IntRectangle((sfVector2f){0,0},vsize.x,vsize.y);
    set_IntRectangle_To_Sprite(bg->rect,bg->spt);
  }else{
    bg->rect=create_IntRectangle(posInImage,width,height);
    set_IntRectangle_To_Sprite(bg->rect,bg->spt);
  }
  sfSprite_setScale(bg->spt,(sfVector2f){1,1});
  set_SpriteFullscreen(window,bg->spt);
  
  return bg;
}

Backg *initBackgScale(sfRenderWindow *window, char *path, sfVector2f posInImage, int width, int height, sfVector2f scale){
  Backg *bg=(Backg*)malloc(sizeof(Backg));
  bg->tex=create_Texture(path);
  bg->spt=create_Sprite(bg->tex);
  
  if(width==0 || height==0){
    bg->rect=NULL;
  }else{
    bg->rect=create_IntRectangle(posInImage,width,height);
    set_IntRectangle_To_Sprite(bg->rect,bg->spt);
  }
  
  sfSprite_setScale(bg->spt,scale);
  set_SpriteFullscreen(window,bg->spt);
  
  return bg;
}

Button *initButton(char *path, sfVector2f posInImage, int width, int height, sfVector2f scale, sfVector2f posInWindow){
  Button *btn=(Button*)malloc(sizeof(Button));
  btn->tex=create_Texture(path);
  btn->spt=create_Sprite(btn->tex);
  sfSprite_setScale(btn->spt,scale);
  
  if(width==0 || height==0){
    btn->rect=NULL;
  }else{
    btn->rect=create_IntRectangle(posInImage,width,height);
    set_IntRectangle_To_Sprite(btn->rect,btn->spt);
  }
  set_Position_Sprite(btn->spt, posInWindow);
  
  return btn;
}

void destroy_Home(Home *home){
  destroy_Backg(home->backg);
  destroy_Button(home->btnStart);
  destroy_Button(home->btnExit);
}

void destroy_Backg(Backg *bg){
  destroy_Texture(bg->tex);
  destroy_Sprite(bg->spt);
  destroy_IntRectangle(bg->rect);
}

void destroy_Button(Button *btn){
  destroy_Texture(btn->tex);
  destroy_Sprite(btn->spt);
  destroy_IntRectangle(btn->rect);
}


/**
* @brief Add the texture in the Texture tab of the menu
*
* @param menu Struct which stocks the Texture tab
* @param texture Texture pointer which is stocked
*/
/*void add_TabT(Menu *menu, sfTexture *texture){
  if(*(menu->nbtabT)<NB_MAX_TAB){
    menu->tabT[(*(menu->nbtabT))]=texture;
    (*(menu->nbtabT))++;
  }else{
    fprintf(stderr,"Could not add a texture\n");
    return NULL;
  }
}*/


/**
* @brief Add the sprite in the Sprite tab of the menu
*
* @param menu Struct which stocks the Sprite tab
* @param sprite Sprite pointer which is stocked
*/
/*void add_TabS(Menu *menu, sfSprite *sprite){
  if(*(menu->nbtabS)<NB_MAX_TAB){
    menu->tabS[*(menu->nbtabS)]=sprite;
    (*(menu->nbtabS))++;
  }else{
    fprintf(stderr,"Could not add a sprite\n");
    return NULL;
  }
}*/

/**
* @brief Add the IntRect in the IntRect tab of the menu
*
* @param menu Struct which stocks the IntRect tab
* @param rect IntRect pointer which is stocked
*/
/*void add_TabR(Menu *menu, sfIntRect *rect){
  if(*(menu->nbtabR)<NB_MAX_TAB){
    menu->tabR[*(menu->nbtabR)]=rect;
    (*(menu->nbtabR))++;
  }else{
    fprintf(stderr,"Could not add a IntRect\n");
    return NULL;
  }
}*/

/**
* @brief Free the allocated memory of all the texture of the Texture tab of the menu
*
* @param menu Struct which stocks the Texture tab
*/
/*void destroy_TabT(Menu *menu){
  int i;
  for(i=0;i<*(menu->nbtabT);i++){
    destroy_Texture(menu->tabT[i]);
  }
}*/

/**
* @brief Free the allocated memory of all the sprite of the Sprite tab of the menu
*
* @param menu Struct which stocks the Sprite tab
*/
/*void destroy_TabS(Menu *menu){
  int i;
  for(i=0;i<*(menu->nbtabS);i++){
    destroy_Sprite(menu->tabS[i]);
  }
}*/

/**
* @brief Free the allocated memory of all the IntRect of the IntRect tab of the menu
*
* @param menu Struct which stocks the IntRect tab
*/
/*void destroy_TabR(Menu *menu){
  int i;
  for(i=0;i<*(menu->nbtabR);i++){
    destroy_IntRectangle(menu->tabR[i]);
  }
}*/

void pressButton(sfRenderWindow *window,Home *home, sfSprite *sprite, sfVector2f scale){
  sfVector2f vectP=sfSprite_getPosition(sprite);
  sfVector2f newvectP;

  int xsize=get_sizeIntRect(sprite).x*sfSprite_getScale(sprite).x;
  int ysize=get_sizeIntRect(sprite).y*sfSprite_getScale(sprite).y;
  sfSprite_scale(sprite,scale);

  if(scale.x>=1){
    newvectP.x=vectP.x-(scale.x-1)*xsize/2;
    newvectP.y=vectP.y-(scale.y-1)*ysize/2;
  }else{
    newvectP.x=vectP.x+scale.x*xsize/2;
    newvectP.y=vectP.y+scale.y*ysize/2;
  }
  set_Position_Sprite(sprite,newvectP);
  display_Sprite3(home->backg->spt,home->btnStart->spt,home->btnExit->spt,window,sfBlack);
  sfSleep(sfMilliseconds(100));
  
  sfVector2f descale=(sfVector2f){1/scale.x,1/scale.y};
  sfSprite_scale(sprite,descale);
  set_Position_Sprite(sprite,vectP);
  sfSleep(sfMilliseconds(100));
}



int menu_loop(sfRenderWindow *fenetre){
  //Init btns backg and home
  Backg *bgHome=initBackg(fenetre,"./resources/others/Menubg.png", (sfVector2f){155,110}, 1227, 715);
  Button *btnStart=initButton("./resources/others/btn.png",(sfVector2f){543,121},420,183, (sfVector2f){0.5,0.5}, (sfVector2f){395,180});
  Button *btnExit=initButton("./resources/others/btn.png",(sfVector2f){543,756},420,183, (sfVector2f){0.5,0.5}, (sfVector2f){395,300});

  Home *home = initHome(bgHome, btnStart, btnExit);
  
  //Init texture btnLevel
  sfTexture *texBtnLevel=create_Texture("./resources/others/btnLevel.png");
  if (texBtnLevel==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
    destroy_Window(fenetre);
    return 1;
  }

  //Init sprite btnLevel
  sfSprite *sptBtnLevel=create_Sprite(texBtnLevel);
  if (sptBtnLevel==NULL) {                                      //Est ce qu'on veut vrmt stopper ?
    destroy_Window(fenetre);
    return 1;
  }
  
  //Init IntRect btnLevel
  sfIntRect *rectBtnLevel=create_IntRectangle((sfVector2f){31,48},348,290);
  
  set_IntRectangle_To_Sprite(rectBtnLevel,sptBtnLevel);
  //Set sptBtnLevel
  sfSprite_setScale(sptBtnLevel,(sfVector2f){0.6,0.6});
  //Set position sptBtnLevel
  center_Sprite(fenetre, sptBtnLevel);
  
  //A utiliser seulement pour définir une hitbox précise d'une image
  /*sfTexture *texTest=create_Texture("./resources/others/btn.png");
  sfSprite *sptTest=create_Sprite(texTest);
  sfSprite_setScale(sptTest,(sfVector2f){0.586,0.586});
  test_hitbox(fenetre,sptTest); // hg :  318/73  bd : 564/181     sans scale  hg 317/443 => bd : 565/549 */
  
  //Display fenetre
  display_Sprite3(home->backg->spt,home->btnStart->spt,home->btnExit->spt,fenetre,sfBlack);
  
  //Boucle d'action Menu
  while(sfRenderWindow_isOpen(fenetre)){
    sfEvent event;
    int a = 0;
    while(sfRenderWindow_pollEvent(fenetre, &event)){
      if(event.type==sfEvtClosed || event.key.code==sfKeyEscape){
        sfRenderWindow_close(fenetre);
      }
      if(event.mouseButton.button==sfMouseLeft){
        if(inHitbox_Sprite(home->btnStart->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
          pressButton(fenetre,home, btnStart->spt,(sfVector2f){1.2,1.2});
          a++;
          break;
        }
        if(inHitbox_Sprite(home->btnExit->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
          pressButton(fenetre,home, btnExit->spt,(sfVector2f){1.2,1.2});
          sfRenderWindow_close(fenetre);
        }
      }
    }
    if(a!=0){
      break;
    }
  }
  
  //Display Menu Level
  //display_Sprite2(home->backg->spt,sptBtnLevel,fenetre,sfBlack);
  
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
          display_Sprite2(home->backg->spt,sptBtnLevel,fenetre,sfBlack);
          sfSleep(sfMilliseconds(100));
          sfSprite_setScale(sptBtnLevel,(sfVector2f){0.3,0.3});
          center_Sprite(fenetre, sptBtnLevel);
          display_Sprite2(home->backg->spt,sptBtnLevel,fenetre,sfBlack);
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
  
  destroy_Home(home);
  
  //destroy test
  /*destroy_Texture(texTest);
  destroy_Sprite(sptTest);
  destroy_Home(home);*/
  
  return 0;
}
