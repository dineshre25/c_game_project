#include <stdio.h>
#include <stdlib.h>
#include <SFML/Graphics.h>
#include <SFML/System.h>
#include "display.h"
#include "menu.h"

#define NB_MAX_TAB 10

Home *initHome(Backg *backg, Button *btnStart, Button *btnExit){
  Home *home=(Home*)malloc(sizeof(Home));
  
  home->backg=backg;
  home->btnStart=btnStart;
  home->btnExit=btnExit;

  return home;
}

Menu *initMenu(Backg *backg, Button *btnHome){
  Menu *menu=(Menu*)malloc(sizeof(Menu));
  
  menu->backg=backg;
  menu->btnHome=btnHome;
  menu->tabCase=(Case**)malloc(sizeof(Case*)*NB_MAX_TAB);
  
  menu->nbtabCase=(int*)malloc(sizeof(int));
  
  *(menu->nbtabCase)=0;

  return menu;
}

MenuPause *initMenuPause(Button *backg, Button *btnPlay, Button *btnMenu){
  MenuPause *menuP=(MenuPause*)malloc(sizeof(MenuPause));
  
  menuP->backg=backg;
  menuP->btnPlay=btnPlay;
  menuP->btnMenu=btnMenu;

  return menuP;
}


Backg *initBackg(sfRenderWindow *window, char *path, sfVector2f posInImage, int width, int height){
  Backg *bg=(Backg*)malloc(sizeof(Backg));
  bg->tex=create_Texture(path);
  bg->spt=create_Sprite(bg->tex);
  
  if(width==0 || height==0){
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

Button *initButton(char *path, sfVector2f posInImage, int width, int height, sfVector2f scale, sfVector2f posInWindow){
  Button *btn=(Button*)malloc(sizeof(Button));
  btn->tex=create_Texture(path);
  btn->spt=create_Sprite(btn->tex);
  sfSprite_setScale(btn->spt,scale);
  
  if(width==0 || height==0){
    sfVector2u vsize=get_sizeTexture(btn->tex);
    btn->rect=create_IntRectangle((sfVector2f){0,0},vsize.x,vsize.y);
    set_IntRectangle_To_Sprite(btn->rect,btn->spt);
  }else{
    btn->rect=create_IntRectangle(posInImage,width,height);
    set_IntRectangle_To_Sprite(btn->rect,btn->spt);
  }
  set_Position_Sprite(btn->spt, posInWindow);
  
  return btn;
}

Case *initCase(char *path, sfVector2f posInImage, int width, int height, sfVector2f scale, sfVector2f posInWindow){
  Case *newcase=(Case*)malloc(sizeof(Case));
  newcase->tex=create_Texture(path);
  newcase->spt=create_Sprite(newcase->tex);
  sfSprite_setScale(newcase->spt,scale);
  
  if(width==0 || height==0){
    sfVector2u vsize=get_sizeTexture(newcase->tex);
    newcase->rect=create_IntRectangle((sfVector2f){0,0},vsize.x,vsize.y);
    set_IntRectangle_To_Sprite(newcase->rect,newcase->spt);
  }else{
    newcase->rect=create_IntRectangle(posInImage,width,height);
    set_IntRectangle_To_Sprite(newcase->rect,newcase->spt);
  }
  set_Position_Sprite(newcase->spt, posInWindow);
  return newcase;
}


void destroy_Home(Home *home){
  destroy_Backg(home->backg);
  destroy_Button(home->btnStart);
  destroy_Button(home->btnExit);
  free(home);
}

void destroy_Menu(Menu *menu){
  destroy_Backg(menu->backg);
  destroy_Button(menu->btnHome);
  destroy_TabCase(menu);
  free(menu->nbtabCase);
  free(menu);
}

void destroy_MenuPause(MenuPause *menuP){
  destroy_Button(menuP->backg);
  destroy_Button(menuP->btnPlay);
  destroy_Button(menuP->btnMenu);
  free(menuP);
}

void destroy_Backg(Backg *bg){
  destroy_Texture(bg->tex);
  destroy_Sprite(bg->spt);
  destroy_IntRectangle(bg->rect);
  free(bg);
}

void destroy_Button(Button *btn){
  destroy_Texture(btn->tex);
  destroy_Sprite(btn->spt);
  destroy_IntRectangle(btn->rect);
  free(btn);
}

void destroy_Case(Case *c){
  destroy_Texture(c->tex);
  destroy_Sprite(c->spt);
  destroy_IntRectangle(c->rect);
  free(c);
}

void destroy_TabCase(Menu *menu){
  int i;
  for(i=0;i<(*(menu->nbtabCase));i++){
    destroy_Case(menu->tabCase[i]);
  }
  free(menu->tabCase);
}



void add_TabCase(Menu *menu, Case *newcase){
  if(*(menu->nbtabCase)<NB_MAX_TAB){
    menu->tabCase[(*(menu->nbtabCase))]=newcase;
    (*(menu->nbtabCase))++;
  }else{
    fprintf(stderr,"Could not add a new case\n");
    return NULL;
  }
}


void pressButtonHome(sfRenderWindow *window,Home *home, sfSprite *sprite, sfVector2f scale){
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
  sfSleep(sfMilliseconds(50));
  
  sfVector2f descale=(sfVector2f){1/scale.x,1/scale.y};
  sfSprite_scale(sprite,descale);
  set_Position_Sprite(sprite,vectP);
  display_Sprite3(home->backg->spt,home->btnStart->spt,home->btnExit->spt,window,sfBlack);
  sfSleep(sfMilliseconds(50));
}

void pressButtonMenu(sfRenderWindow *window,Menu *menu, sfSprite *sprite, sfVector2f scale){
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
  display_Sprite3(menu->backg->spt,menu->tabCase[0]->spt,menu->btnHome->spt,window,sfBlack);
  sfSleep(sfMilliseconds(50));
  
  sfVector2f descale=(sfVector2f){1/scale.x,1/scale.y};
  sfSprite_scale(sprite,descale);
  set_Position_Sprite(sprite,vectP);
  display_Sprite3(menu->backg->spt,menu->tabCase[0]->spt,menu->btnHome->spt,window,sfBlack);
  sfSleep(sfMilliseconds(50));
}



int home_loop(sfRenderWindow *fenetre){
  //Init btns backg and home
  Backg *bgHome=initBackg(fenetre,"./resources/others/Menubg.png", (sfVector2f){155,110}, 1227, 715);
  Button *btnStart=initButton("./resources/others/btn.png",(sfVector2f){265,61},207,91, (sfVector2f){1,1}, (sfVector2f){398,150});
  Button *btnExit=initButton("./resources/others/btn.png",(sfVector2f){265,369},207,91, (sfVector2f){1,1}, (sfVector2f){398,270});

  Home *home = initHome(bgHome, btnStart, btnExit);
  
  //A utiliser seulement pour définir une position précise sur un fond (ex : backg)
  //test_positionBackg(fenetre, home->backg->spt);
  
  //A utiliser seulement pour définir une hitbox précise d'une image
  /*sfTexture *texTest=create_Texture("./resources/others/cases.png");
  sfSprite *sptTest=create_Sprite(texTest);
  sfSprite_setScale(sptTest,(sfVector2f){1,1});
  test_hitbox(fenetre,sptTest); // hg :  318/73  bd : 564/181     sans scale  hg 317/443 => bd : 565/549
  destroy_Texture(texTest);
  destroy_Sprite(sptTest);
  sfRenderWindow_close(fenetre);*/
  
  //Boucle d'action Home
    //Display fenetre
    display_Sprite3(home->backg->spt,home->btnStart->spt,home->btnExit->spt,fenetre,sfBlack);
    while(sfRenderWindow_isOpen(fenetre)){
      sfEvent event;
      while(sfRenderWindow_pollEvent(fenetre, &event)){
        if(event.type==sfEvtClosed || event.key.code==sfKeyEscape){
          sfRenderWindow_close(fenetre);
        }
        if(event.mouseButton.button==sfMouseLeft){
          if(inHitbox_Sprite(home->btnStart->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
            pressButtonHome(fenetre,home, home->btnStart->spt,(sfVector2f){1.2,1.2});
            destroy_Home(home);
            return 1;
          }
          if(inHitbox_Sprite(home->btnExit->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
            pressButtonHome(fenetre,home, home->btnExit->spt,(sfVector2f){1.2,1.2});
            sfRenderWindow_close(fenetre);
          }
        }
      }
    }
  
  destroy_Home(home);

  return 3;
}

int menu_loop(sfRenderWindow *window){
  //Init cases, btn and Menu
  Backg *bgMenu=initBackg(window,"./resources/others/Menubg.png", (sfVector2f){155,110}, 1227, 715);
  Button *btnHome=initButton("./resources/others/btn.png",(sfVector2f){265,267},207,91, (sfVector2f){0.7,0.7}, (sfVector2f){126,102});
  Menu *menu=initMenu(bgMenu, btnHome);
  Case *case1=initCase("./resources/others/cases.png",(sfVector2f){45,41},154,143, (sfVector2f){0.7,0.7}, (sfVector2f){200,231});
  add_TabCase(menu, case1);
  Case *case2=initCase("./resources/others/cases.png",(sfVector2f){230,41},154,143, (sfVector2f){0.7,0.7}, (sfVector2f){375,231});
  add_TabCase(menu, case2);
  Case *case3=initCase("./resources/others/cases.png",(sfVector2f){415,41},154,143, (sfVector2f){0.7,0.7}, (sfVector2f){550,231});
  add_TabCase(menu, case3);
  Case *case4=initCase("./resources/others/cases.png",(sfVector2f){45,225},154,143, (sfVector2f){0.7,0.7}, (sfVector2f){725,231});
  add_TabCase(menu, case4);

  //Display Menu Level
  display_cases(menu, window, sfBlack);
    
  //Boucle d'action Menu Level
  while(sfRenderWindow_isOpen(window)){
      sfEvent event;
      while(sfRenderWindow_pollEvent(window, &event)){
        if(event.type==sfEvtClosed || event.key.code==sfKeyEscape){
          sfRenderWindow_close(window);
        }
        if(event.mouseButton.button==sfMouseLeft){
          if(inHitbox_Sprite(menu->btnHome->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
            pressButtonMenu(window,menu, menu->btnHome->spt,(sfVector2f){1.2,1.2});
            destroy_Menu(menu);
            return 2;
          }
          if(inHitbox_Sprite(menu->tabCase[0]->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
            pressButtonMenu(window,menu, menu->tabCase[0]->spt,(sfVector2f){1.2,1.2});
            destroy_Menu(menu);
            return 1;
          }
        }
      }
  }
  destroy_Menu(menu);
  return 3;
}

int menuPause_loop(sfRenderWindow *window){
  //Init btns backg and menuP
  Button *bgMenuPause=initButton("./resources/others/menuPause.png",(sfVector2f){20,31},221,188, (sfVector2f){2,2.5}, (sfVector2f){276,65});
  Button *btnPlay=initButton("./resources/others/btn.png",(sfVector2f){29,165},217,93, (sfVector2f){1,1}, (sfVector2f){398,170});
  Button *btnMenu=initButton("./resources/others/btn.png",(sfVector2f){265,267},207,91, (sfVector2f){1,1}, (sfVector2f){402,365});
  
  MenuPause *menuP=initMenuPause(bgMenuPause, btnPlay, btnMenu);
  
  //Draw the MenuPause to keep the game in the background
  sfRenderWindow_drawSprite(window,menuP->backg->spt,NULL);
  sfRenderWindow_drawSprite(window,menuP->btnPlay->spt,NULL);
  sfRenderWindow_drawSprite(window,menuP->btnMenu->spt,NULL);
  sfRenderWindow_display(window);
  
   while(sfRenderWindow_isOpen(window)){
      sfEvent event;
      while(sfRenderWindow_pollEvent(window, &event)){
        if(event.type==sfEvtClosed || event.key.code==sfKeyEscape){
          sfRenderWindow_close(window);
        }
        if(event.mouseButton.button==sfMouseLeft){
          if(inHitbox_Sprite(menuP->btnPlay->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
            destroy_MenuPause(menuP);
            return 1;
          }
          if(inHitbox_Sprite(menuP->btnMenu->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
            destroy_MenuPause(menuP);
            return 2;
          }
        }
      }
    }
  destroy_MenuPause(menuP);
  return 3;
}
