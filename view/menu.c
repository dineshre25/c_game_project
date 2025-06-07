#include <stdio.h>
#include <stdlib.h>
#include <SFML/Graphics.h>
#include <SFML/System.h>
#include "display.h"
#include "menu.h"


#define NB_MAX_TAB 10


/**
* @brief Initialize the home of the video game
*
* @param backg Background of the home
* @param btnStart Button to enter in the menu of levels
* @param btnExit Button to exit the video game and close the window
*
* @return Home initialized or NULL if the malloc fails
*/
Home *initHome(Backg *backg, Button *btnStart, Button *btnExit){
  Home *home=(Home*)malloc(sizeof(Home));
  if(home==NULL){
    printf("Could not allocted memory for home\n");
    return NULL;
  }
  
  home->backg=backg;
  home->btnStart=btnStart;
  home->btnExit=btnExit;

  return home;
}

/**
* @brief Initialize the menu of the video game
*
* @param backg Background of the menu
* @param btnHome Button to come back in the home of the video game 
*
* @return Menu initialized or NULL if the malloc fails
*/
Menu *initMenu(Backg *backg, Button *btnHome){
  Menu *menu=(Menu*)malloc(sizeof(Menu));
  if(menu==NULL){
    printf("Could not allocted memory for menu\n");
    return NULL;
  }
  
  
  menu->backg=backg;
  menu->btnHome=btnHome;
  menu->tabCase=(Case**)malloc(sizeof(Case*)*NB_MAX_TAB);
  
  menu->nbtabCase=(int*)malloc(sizeof(int));
  
  *(menu->nbtabCase)=0;

  return menu;
}


/**
* @brief Initialize the menu Pause of the game
*
* @param backg Background of the menu Pause
* @param btnPlay Button to come back in the game 
* @param btnMenu Button to come back in the menu of levels 
* @param btnExit Button to leave the video game 
*
* @return MenuPause initialized or NULL if the malloc fails
*/
MenuPause *initMenuPause(Button *backg, Button *btnPlay, Button *btnMenu, Button *btnExit){
  MenuPause *menuP=(MenuPause*)malloc(sizeof(MenuPause));
  if(menuP==NULL){
    printf("Could not allocted memory for menu Pause\n");
    return NULL;
  }
  
  
  menuP->backg=backg;
  menuP->btnPlay=btnPlay;
  menuP->btnMenu=btnMenu;
  menuP->btnExit=btnExit;

  return menuP;
}

/**
* @brief Initialize the menu Win at the end of the game
*
* @param backg Background of the menu Win
* @param btnPlay Button to replay the level
* @param btnMenu Button to come back in the menu of levels
*
* @return MenuWin initialized or NULL if the malloc fails
*/
MenuWin *initMenuWin(Button *backg, Button *btnPlay, Button *btnMenu){
  MenuWin *menuW=(MenuWin*)malloc(sizeof(MenuWin));
  if(menuW==NULL){
    printf("Could not allocted memory for menu Win\n");
    return NULL;
  }
  
  
  menuW->backg=backg;
  menuW->btnPlay=btnPlay;
  menuW->btnMenu=btnMenu;

  return menuW;
}

/**
* @brief Initialize the menu Lose at the end of the game
*
* @param backg Background of the menu Lose
* @param btnTryAgain Button to retry the level
* @param btnMenu Button to come back in the menu of levels 
*
* @return MenuLose initialized or NULL if the malloc fails
*/
MenuLose *initMenuLose(Button *backg, Button *btnTryAgain, Button *btnMenu){
  MenuLose *menuL=(MenuLose*)malloc(sizeof(MenuLose));
  if(menuL==NULL){
    printf("Could not allocted memory for menu Lose\n");
    return NULL;
  }
  
  
  menuL->backg=backg;
  menuL->btnTryAgain=btnTryAgain;
  menuL->btnMenu=btnMenu;

  return menuL;
}

/**
* @brief Initialize the menu Characters to choose your character before playing
*
* @param backg Background of the menu Characters
* @param btnLevel Button to come back in the menu of levels 
* @param btnCharac1 Button to choose the character number 1
* @param btnCharac2 Button to choose the character number 2
* @param btnCharac3 Button to choose the character number 3
* @param btnCharac4 Button to choose the character number 4
*
* @return MenuCharac initialized or NULL if the malloc fails
*/
MenuCharac *initMenuCharac(Button *backg, Button *btnLevel, Button *btnCharac1, Button *btnCharac2, Button *btnCharac3, Button *btnCharac4){
  MenuCharac *menuCharac=(MenuCharac*)malloc(sizeof(MenuCharac));
  if(menuCharac==NULL){
    printf("Could not allocted memory for menu Pause\n");
    return NULL;
  }
  
  
  menuCharac->backg=backg;
  menuCharac->btnLevel=btnLevel;
  menuCharac->btnCharac1=btnCharac1;
  menuCharac->btnCharac2=btnCharac2;
  menuCharac->btnCharac3=btnCharac3;
  menuCharac->btnCharac4=btnCharac4;

  return menuCharac;
}

/**
* @brief Initialize the background
*
* @param window Window where the background would be displayed in fullscreen
* @param path Path of the texture in folders 
* @param posInImage Origin of the sprite for a potential IntRect
* @param width Width of the sprite for a potential IntRect
* @param height Height of the sprite for a potential IntRect
*
* @return Backg initialized or NULL if the malloc fails
*/
Backg *initBackg(sfRenderWindow *window, char *path, sfVector2f posInImage, int width, int height){
  Backg *bg=(Backg*)malloc(sizeof(Backg));
  if(bg==NULL){
    printf("Could not allocted memory for background\n");
    return NULL;
  }
  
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

/**
* @brief Initialize the button
*
* @param path Path of the texture in folders 
* @param posInImage Origin of the sprite for the IntRect
* @param width Width of the sprite for the IntRect
* @param height Height of the sprite for the IntRect
* @param scale Coefficient to resize the sprite
* @param posInWindow Position of the sprite displayed in the window
*
* @return Button initialized or NULL if the malloc fails
*/
Button *initButton(char *path, sfVector2f posInImage, int width, int height, sfVector2f scale, sfVector2f posInWindow){
  Button *btn=(Button*)malloc(sizeof(Button));
  if(btn==NULL){
    printf("Could not allocted memory for button\n");
    return NULL;
  }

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

/**
* @brief Initialize the case of the different levels
*
* @param path Path of the texture in folders 
* @param posInImage Origin of the sprite for the IntRect
* @param width Width of the sprite for the IntRect
* @param height Height of the sprite for the IntRect
* @param scale Coefficient to resize the sprite
* @param posInWindow Position of the sprite displayed in the window
*
* @return Case initialized or NULL if the malloc fails
*/
Case *initCase(char *path, sfVector2f posInImage, int width, int height, sfVector2f scale, sfVector2f posInWindow){
  Case *newcase=(Case*)malloc(sizeof(Case));
  if(newcase==NULL){
    printf("Could not allocted memory for case \n");
    return NULL;
  }
  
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

/**
* @brief Display the window with the menu and its levels
*
* @param menu Menu of levels displayed on the window
* @param window Window displayed
* @param color Color of background
*/
void display_cases(const Menu *menu, sfRenderWindow *window, sfColor color){
    sfRenderWindow_clear(window, color);
    sfRenderWindow_drawSprite(window,menu->backg->spt,NULL);
    for(int i=0;i<*(menu->nbtabCase);i++){
		sfRenderWindow_drawSprite(window,menu->tabCase[i]->spt,NULL);
    }
    sfRenderWindow_drawSprite(window,menu->btnHome->spt,NULL);
    sfRenderWindow_display(window);
}

/**
* @brief Free the allocated memory of the home
*
* @param home Home with an allocated memory
*/
void destroy_Home(Home *home){
  destroy_Backg(home->backg);
  destroy_Button(home->btnStart);
  destroy_Button(home->btnExit);
  free(home);
}

/**
* @brief Free the allocated memory of the menu
*
* @param menu Menu with an allocated memory
*/
void destroy_Menu(Menu *menu){
  destroy_Backg(menu->backg);
  destroy_Button(menu->btnHome);
  destroy_TabCase(menu);
  free(menu->nbtabCase);
  free(menu);
}

/**
* @brief Free the allocated memory of the  menu Pause
*
* @param menuP MenuPause with an allocated memory
*/
void destroy_MenuPause(MenuPause *menuP){
  destroy_Button(menuP->backg);
  destroy_Button(menuP->btnPlay);
  destroy_Button(menuP->btnMenu);
  destroy_Button(menuP->btnExit);
  free(menuP);
}

/**
* @brief Free the allocated memory of the  menu Win
*
* @param menuW MenuWin with an allocated memory
*/
void destroy_MenuWin(MenuWin *menuW){
  destroy_Backg(menuW->backg);
  destroy_Button(menuW->btnPlay);
  destroy_Button(menuW->btnMenu);
  free(menuW);
}

/**
* @brief Free the allocated memory of the  menu Lose
*
* @param menuL MenuLose with an allocated memory
*/
void destroy_MenuLose(MenuLose *menuL){
  destroy_Backg(menuL->backg);
  destroy_Button(menuL->btnTryAgain);
  destroy_Button(menuL->btnMenu);
  free(menuL);
}

/**
* @brief Free the allocated memory of the menuCharac
*
* @param menuC MenuCharac with an allocated memory
*/
void destroy_MenuCharac(MenuCharac *menuC){
  destroy_Backg(menuC->backg);
  destroy_Button(menuC->btnLevel);
  destroy_Button(menuC->btnCharac1);
  destroy_Button(menuC->btnCharac2);
  destroy_Button(menuC->btnCharac3);
  destroy_Button(menuC->btnCharac4);
  free(menuC);
}

/**
* @brief Free the allocated memory of the background
*
* @param bg Background with an allocated memory
*/
void destroy_Backg(Backg *bg){
  destroy_Texture(bg->tex);
  destroy_Sprite(bg->spt);
  destroy_IntRectangle(bg->rect);
  free(bg);
}

/**
* @brief Free the allocated memory of the button
*
* @param btn Button with an allocated memory
*/
void destroy_Button(Button *btn){
  destroy_Texture(btn->tex);
  destroy_Sprite(btn->spt);
  destroy_IntRectangle(btn->rect);
  free(btn);
}

/**
* @brief Free the allocated memory of the case
*
* @param c Case with an allocated memory
*/
void destroy_Case(Case *c){
  destroy_Texture(c->tex);
  destroy_Sprite(c->spt);
  destroy_IntRectangle(c->rect);
  free(c);
}

/**
* @brief Free the allocated memory of the tabCase
*
* @param menu Menu whose the tabCase has an allocated memory
*/
void destroy_TabCase(Menu *menu){
  int i;
  for(i=0;i<(*(menu->nbtabCase));i++){
    destroy_Case(menu->tabCase[i]);
  }
  free(menu->tabCase);
}

/**
* @brief Add the case in the tabCase of the menu and update the counting variable
*
* @param menu Menu with the tab of the cases
* @param newcase Case which would be added in the tabCase of the menu
*/
void add_TabCase(Menu *menu, Case *newcase){
  if(*(menu->nbtabCase)<NB_MAX_TAB){
    menu->tabCase[(*(menu->nbtabCase))]=newcase;
    (*(menu->nbtabCase))++;
  }else{
    fprintf(stderr,"Could not add a new case\n");
  }
}

/**
* @brief Displayed the press animation for home button
*
* @param window Window where the button is displayed
* @param home Home of the video game
* @param sprite Sprite of the button which is displayed
* @param scale Coefficient to resize the button during the animation
*/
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

/**
* @brief Displayed the press animation for menu button
*
* @param window Window where the button is displayed
* @param menu Menu of the video game
* @param sprite Sprite of the button which is displayed
* @param scale Coefficient to resize the button during the animation
*/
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
  display_cases(menu, window, sfBlack);
  sfSleep(sfMilliseconds(50));
  
  sfVector2f descale=(sfVector2f){1/scale.x,1/scale.y};
  sfSprite_scale(sprite,descale);
  set_Position_Sprite(sprite,vectP);
  display_cases(menu, window, sfBlack);
  sfSleep(sfMilliseconds(50));
}

/**
* @brief Displayed the press animation for MenuPause button
*
* @param window Window where the button is displayed
* @param menuP MenuPause of the level
* @param sprite Sprite of the button which is displayed
* @param scale Coefficient to resize the button during the animation
*/
void pressButtonMenuPause(sfRenderWindow *window, MenuPause *menuP, sfSprite *sprite, sfVector2f scale){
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
  sfRenderWindow_clear(window, sfBlack);
  sfRenderWindow_drawSprite(window,menuP->backg->spt,NULL);
  sfRenderWindow_drawSprite(window,menuP->btnPlay->spt,NULL);
  sfRenderWindow_drawSprite(window,menuP->btnMenu->spt,NULL);
  sfRenderWindow_drawSprite(window,menuP->btnExit->spt,NULL);
  sfRenderWindow_display(window);
  sfSleep(sfMilliseconds(50));
  
  sfVector2f descale=(sfVector2f){1/scale.x,1/scale.y};
  sfSprite_scale(sprite,descale);
  set_Position_Sprite(sprite,vectP);
  sfRenderWindow_clear(window, sfBlack);
  sfRenderWindow_drawSprite(window,menuP->backg->spt,NULL);
  sfRenderWindow_drawSprite(window,menuP->btnPlay->spt,NULL);
  sfRenderWindow_drawSprite(window,menuP->btnMenu->spt,NULL);
  sfRenderWindow_drawSprite(window,menuP->btnExit->spt,NULL);
  sfRenderWindow_display(window);
  sfSleep(sfMilliseconds(50));
}



/**
* @brief Loop of the home menu
*
* @param window Window where the home is displayed
*
* @return STATE_MENU if button Start is pressed or STATE_EXIT if the window want to be closed
*/
int home_loop(sfRenderWindow *window){
  //Init btns backg and home
  Backg *bgHome=initBackg(window,"./resources/others/Menubg.png", (sfVector2f){155,110}, 1227, 715);
  Button *btnStart=initButton("./resources/others/btn.png",(sfVector2f){265,61},207,91, (sfVector2f){1,1}, (sfVector2f){398,120});
  Button *btnExit=initButton("./resources/others/btn.png",(sfVector2f){265,369},207,91, (sfVector2f){1,1}, (sfVector2f){398,240});

  Home *home = initHome(bgHome, btnStart, btnExit);
  
  //A utiliser seulement pour définir une position précise sur un fond (ex : backg) AAAAAAAAAAAAAAAAAAAA Enlever avant rendre code
  //test_positionBackg(window, home->backg->spt);
  
  //A utiliser seulement pour définir une hitbox précise d'une image
  /*sfTexture *texTest=create_Texture("./resources/others/infinite.png");
  sfSprite *sptTest=create_Sprite(texTest);
  sfSprite_setScale(sptTest,(sfVector2f){1,1});
  test_hitbox(window,sptTest); // hg :  318/73  bd : 564/181     sans scale  hg 317/443 => bd : 565/549
  destroy_Texture(texTest);
  destroy_Sprite(sptTest);
  sfRenderWindow_close(window);*/
  
  //Boucle d'action Home
    //Display window
    display_Sprite3(home->backg->spt,home->btnStart->spt,home->btnExit->spt,window,sfBlack);
    while(sfRenderWindow_isOpen(window)){
      sfEvent event;
      while(sfRenderWindow_pollEvent(window, &event)){
        if(event.type==sfEvtClosed || event.key.code==sfKeyEscape){
          sfRenderWindow_close(window);
          destroy_Home(home);
          return STATE_EXIT;
        }
        if(event.mouseButton.button==sfMouseLeft){
          if(inHitbox_Sprite(home->btnStart->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
            pressButtonHome(window,home, home->btnStart->spt,(sfVector2f){1.2,1.2});
            destroy_Home(home);
            return STATE_MENU;
          }
          if(inHitbox_Sprite(home->btnExit->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
            pressButtonHome(window,home, home->btnExit->spt,(sfVector2f){1.2,1.2});
            sfRenderWindow_close(window);
            destroy_Home(home);
            return STATE_EXIT;
          }
        }
      }
    }
  destroy_Home(home);

  return STATE_EXIT;
}

/**
* @brief Loop of the menu of levels
*
* @param window Window where the menu is displayed
*
* @return STATE_MENUC if a level is chosen, STATE_HOME if button Home is pressed or STATE_EXIT if the window want to be closed
*/
int menu_loop(sfRenderWindow *window){
  //Init cases, btn and Menu
  Backg *bgMenu=initBackg(window,"./resources/others/Menubg.png", (sfVector2f){155,110}, 1227, 715);
  Button *btnHome=initButton("./resources/others/btn.png",(sfVector2f){265,267},207,91, (sfVector2f){0.7,0.7}, (sfVector2f){126,90});
  Menu *menu=initMenu(bgMenu, btnHome);
  Case *case1=initCase("./resources/others/cases.png",(sfVector2f){45,41},154,143, (sfVector2f){0.7,0.7}, (sfVector2f){300,201});
  add_TabCase(menu, case1);
  Case *case2=initCase("./resources/others/cases.png",(sfVector2f){230,41},154,143, (sfVector2f){0.7,0.7}, (sfVector2f){450,201});
  add_TabCase(menu, case2);
  Case *case3=initCase("./resources/others/infinite.png",(sfVector2f){44,71},404,362, (sfVector2f){0.267,0.2765}, (sfVector2f){600,201});
  add_TabCase(menu, case3);


  //Display Menu Level
  display_cases(menu, window, sfBlack);
    
  //Boucle d'action Menu Level
  while(sfRenderWindow_isOpen(window)){
      sfEvent event;
      while(sfRenderWindow_pollEvent(window, &event)){
        if(event.type==sfEvtClosed || event.key.code==sfKeyEscape){
          sfRenderWindow_close(window);
          destroy_Menu(menu);
          return STATE_EXIT;
        }
        if(event.mouseButton.button==sfMouseLeft && event.type==sfEvtMouseButtonReleased){
          if(inHitbox_Sprite(menu->btnHome->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
            pressButtonMenu(window,menu, menu->btnHome->spt,(sfVector2f){1.2,1.2});
            destroy_Menu(menu);
            return STATE_HOME;
          }
          if(inHitbox_Sprite(menu->tabCase[0]->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
            pressButtonMenu(window,menu, menu->tabCase[0]->spt,(sfVector2f){1.2,1.2});
            destroy_Menu(menu);
            return STATE_LEVEL1;
          }
          if(inHitbox_Sprite(menu->tabCase[1]->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
            pressButtonMenu(window,menu, menu->tabCase[1]->spt,(sfVector2f){1.2,1.2});
            destroy_Menu(menu);
            return STATE_LEVEL2;
          }
          if(inHitbox_Sprite(menu->tabCase[2]->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
            pressButtonMenu(window,menu, menu->tabCase[2]->spt,(sfVector2f){1.2,1.2});
            destroy_Menu(menu);
            return STATE_LEVEL3;
          }
        }
      }
  }
  destroy_Menu(menu);
  return STATE_EXIT;
}

/**
* @brief Loop of the menuPause of the game
*
* @param window Window where the menuPause is displayed
*
* @return STATE_GAME if button Play is pressed, STATE_MENU if button Menu is pressed or STATE_EXIT if the window want to be closed
*/
int menuPause_loop(sfRenderWindow *window){
  //Init btns backg and menuP
  Button *bgMenuPause=initButton("./resources/others/menuPause.png",(sfVector2f){20,31},221,188, (sfVector2f){1,1}, (sfVector2f){0,0});
  center_SpritesScale(window, bgMenuPause->spt, (sfVector2f){200,30});
  sfVector2f v= get_Position_Sprite(bgMenuPause->spt);

  Button *btnPlay=initButton("./resources/others/btn.png",(sfVector2f){29,165},217,93, (sfVector2f){1,1}, (sfVector2f){403,91});
  Button *btnMenu=initButton("./resources/others/btn.png",(sfVector2f){265,267},207,91, (sfVector2f){1,1}, (sfVector2f){408,211});
  Button *btnExit=initButton("./resources/others/btn.png",(sfVector2f){265,369},207,91, (sfVector2f){1,1}, (sfVector2f){408,339});
  
  MenuPause *menuP=initMenuPause(bgMenuPause, btnPlay, btnMenu, btnExit);
  
  //Init dark and transparante background
  sfRectangleShape *shapeTrans = sfRectangleShape_create();
  sfRectangleShape_setSize(shapeTrans,(sfVector2f){(float)get_sizeWindow(window).x,(float)get_sizeWindow(window).y});
  sfRectangleShape_setPosition(shapeTrans,(sfVector2f){0,0});
  sfRectangleShape_setFillColor(shapeTrans, sfColor_fromRGBA(0,0,0,150));
  
  
  //Draw the MenuPause to keep the game in the background
  sfRenderWindow_drawRectangleShape(window,shapeTrans,NULL);
  sfRenderWindow_drawSprite(window,menuP->backg->spt,NULL);
  sfRenderWindow_drawSprite(window,menuP->btnPlay->spt,NULL);
  sfRenderWindow_drawSprite(window,menuP->btnMenu->spt,NULL);
  sfRenderWindow_drawSprite(window,menuP->btnExit->spt,NULL);
  sfRenderWindow_display(window);
  
  sfRectangleShape_destroy(shapeTrans);
  
   while(sfRenderWindow_isOpen(window)){
      sfEvent event;
      while(sfRenderWindow_pollEvent(window, &event)){
        if(event.type==sfEvtClosed ){
          destroy_MenuPause(menuP);
          sfRenderWindow_close(window);
          return STATE_EXIT;
        }
        if(event.key.code==sfKeyEscape && event.type == sfEvtKeyReleased){
            destroy_MenuPause(menuP);
            return STATE_GAME;
        }
        if(event.mouseButton.button==sfMouseLeft && event.type == sfEvtMouseButtonReleased){
          if(inHitbox_Sprite(menuP->btnPlay->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
            destroy_MenuPause(menuP);
            return STATE_GAME;
          }
          if(inHitbox_Sprite(menuP->btnMenu->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
            destroy_MenuPause(menuP);
            return STATE_MENU;
          }
          if(inHitbox_Sprite(menuP->btnExit->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
            destroy_MenuPause(menuP);
            sfRenderWindow_close(window);
            return STATE_EXIT;
          }
        }
      }
    }
  destroy_MenuPause(menuP);
  return STATE_EXIT;
}

/**
* @brief Loop of the menu if level is won
*
* @param window Window where the menu is displayed
*
* @return STATE_GAME if button Play is pressed, STATE_MENU if button Menu is pressed or STATE_EXIT if the window want to be closed
*/
int menuWin_loop(sfRenderWindow *window, double chrono){
 //Init btns backg and menuW
  Button *bgMenu=initButton("./resources/others/menuPause.png",(sfVector2f){20,31},221,188, (sfVector2f){1,1}, (sfVector2f){0,0});
  center_SpritesScale(window, bgMenu->spt, (sfVector2f){50,15});
  Button *btnPlay=initButton("./resources/others/btn.png",(sfVector2f){29,165},217,93, (sfVector2f){1,1}, (sfVector2f){90,380});
  Button *btnMenu=initButton("./resources/others/btn.png",(sfVector2f){265,267},207,91, (sfVector2f){1,1}, (sfVector2f){693,380});
  
  MenuWin *menuW=initMenuWin(bgMenu, btnPlay, btnMenu);
  
  //Background of the map
  Backg *bgMap=initBackg(window,"./resources/others/backg.png", (sfVector2f){0,0}, 626, 351); 
  
  //Init dark and transparante background
  sfRectangleShape *shapeTrans = sfRectangleShape_create();
  sfRectangleShape_setSize(shapeTrans,(sfVector2f){(float)get_sizeWindow(window).x,(float)get_sizeWindow(window).y});
  sfRectangleShape_setPosition(shapeTrans,(sfVector2f){0,0});
  sfRectangleShape_setFillColor(shapeTrans, sfColor_fromRGBA(0,0,0,150));
  
  //Init Title
  sfText *title=create_Text("./resources/fonts/BagelFatOne.ttf", "CONGRATULATION !", (sfVector2f){2.5,2.5}, (sfVector2f){120,55}, sfWhite);
  
  //Init subText
  sfText *subtitle=create_Text("./resources/fonts/BagelFatOne.ttf", "You win the level", (sfVector2f){2,2}, (sfVector2f){260,150}, sfWhite);
  
  //Init chronoText
  sfText *yourChrono=create_Text("./resources/fonts/chrono.ttf", "Your chrono is : ", (sfVector2f){1.5,1.5}, (sfVector2f){285,270}, sfMagenta);
  sfText *chronoScore=chronoText(chrono, (sfVector2f){1.5,1.5}, (sfVector2f){620,270}, sfMagenta);
  
  //Init sound
  sfSound *soundSniper=sfSound_create();
  sfSoundBuffer *bufSniper=sfSoundBuffer_createFromFile("./resources/sounds/sniper.wav");
  sfSound_setBuffer(soundSniper,bufSniper);
  
  //Draw the MenuWin to keep the game in the background
  sfRenderWindow_drawRectangleShape(window,shapeTrans,NULL);
  sfRenderWindow_drawSprite(window,menuW->backg->spt,NULL);
  sfRenderWindow_drawSprite(window,menuW->btnPlay->spt,NULL);
  sfRenderWindow_drawSprite(window,menuW->btnMenu->spt,NULL);
  //Render the texte
  sfRenderWindow_drawText(window,title,NULL);
  sfRenderWindow_display(window);
  sfSound_play(soundSniper);
  sfSleep(sfMilliseconds(2000));
  sfRenderWindow_drawText(window,subtitle,NULL);
  sfRenderWindow_display(window);
  sfSound_play(soundSniper);
  sfSleep(sfMilliseconds(1500));
  sfRenderWindow_drawText(window,yourChrono,NULL);
  sfRenderWindow_drawText(window,chronoScore,NULL);
  sfRenderWindow_display(window);
  sfSound_play(soundSniper);
  sfSleep(sfMilliseconds(1500));
  
  sfRenderWindow_display(window);
  
  sfRectangleShape_destroy(shapeTrans);
  sfSoundBuffer_destroy(bufSniper);
  sfSound_destroy(soundSniper);
  
   while(sfRenderWindow_isOpen(window)){
      sfEvent event;
      while(sfRenderWindow_pollEvent(window, &event)){
        if(event.type==sfEvtClosed){
          destroy_Backg(bgMap);
          destroy_Text(title);
          destroy_Text(subtitle);
          destroy_Text(chronoScore);
          destroy_Text(yourChrono);
          destroy_MenuWin(menuW);
          sfRenderWindow_close(window);
          return STATE_EXIT;
        }
        if(event.mouseButton.button==sfMouseLeft){
          if(inHitbox_Sprite(menuW->btnPlay->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
            destroy_Backg(bgMap);
            destroy_Text(title);
            destroy_Text(subtitle);
            destroy_Text(chronoScore);
            destroy_Text(yourChrono);
            destroy_MenuWin(menuW);
            return STATE_GAME;
          }
          if(inHitbox_Sprite(menuW->btnMenu->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
            destroy_Backg(bgMap);
            destroy_Text(title);
            destroy_Text(subtitle);
            destroy_Text(chronoScore);
            destroy_Text(yourChrono);
            destroy_MenuWin(menuW);
            return STATE_MENU;
          }
        }
      }
    }
  destroy_Backg(bgMap);
  destroy_Text(title);
  destroy_Text(subtitle);
  destroy_Text(chronoScore);
  destroy_Text(yourChrono);
  destroy_MenuWin(menuW);
  return STATE_EXIT;
}

/**
* @brief Loop of the menu if level is lost
*
* @param window Window where the menu is displayed
*
* @return STATE_GAME if button TryAgain is pressed, STATE_MENU if button Menu is pressed or STATE_EXIT if the window want to be closed
*/
int menuLose_loop(sfRenderWindow *window, double chrono){
 //Init btns backg and menuL
  Button *bgMenu=initButton("./resources/others/menuPause.png",(sfVector2f){20,31},221,188, (sfVector2f){1,1}, (sfVector2f){0,0});
  center_SpritesScale(window, bgMenu->spt, (sfVector2f){50,15});
  Button *btnTryAgain=initButton("./resources/others/btn.png",(sfVector2f){29,165},217,93, (sfVector2f){1,1}, (sfVector2f){90,380});
  Button *btnMenu=initButton("./resources/others/btn.png",(sfVector2f){265,267},207,91, (sfVector2f){1,1}, (sfVector2f){703,380});
  
  MenuLose *menuL=initMenuWin(bgMenu, btnTryAgain, btnMenu);
  
  //Background of the map
  Backg *bgMap=initBackg(window,"./resources/others/backg.png", (sfVector2f){0,0}, 626, 351); 
  
  //Init dark and transparante background
  sfRectangleShape *shapeTrans = sfRectangleShape_create();
  sfRectangleShape_setSize(shapeTrans,(sfVector2f){(float)get_sizeWindow(window).x,(float)get_sizeWindow(window).y});
  sfRectangleShape_setPosition(shapeTrans,(sfVector2f){0,0});
  sfRectangleShape_setFillColor(shapeTrans, sfColor_fromRGBA(0,0,0,150));
  
  //Init Title
  sfText *title=create_Text("./resources/fonts/Creepster.ttf", "LOSER !!!", (sfVector2f){2.5,2.5}, (sfVector2f){400,55}, sfRed);

  //Init Subtitle
  sfText *subtitle=create_Text("./resources/fonts/Creepster.ttf", "You are dead...", (sfVector2f){2,2}, (sfVector2f){350,150}, sfRed);
  
  //Init chronoText
  sfText *yourChrono=create_Text("./resources/fonts/chrono.ttf", "Your chrono was only : ", (sfVector2f){1.5,1.5}, (sfVector2f){220,270}, sfGreen);
  sfText *chronoScore=chronoText(chrono, (sfVector2f){1.5,1.5}, (sfVector2f){690,270}, sfGreen);
  
  //Draw the MenuLose to keep the game in the background
  sfRenderWindow_drawRectangleShape(window,shapeTrans,NULL);
  sfRenderWindow_drawSprite(window,menuL->backg->spt,NULL);
  sfRenderWindow_drawSprite(window,menuL->btnTryAgain->spt,NULL);
  sfRenderWindow_drawSprite(window,menuL->btnMenu->spt,NULL);
  
  //Render the texte
  sfRenderWindow_drawText(window,title,NULL);
  sfRenderWindow_drawText(window,subtitle,NULL);
  sfRenderWindow_drawText(window,yourChrono,NULL);
  sfRenderWindow_drawText(window,chronoScore,NULL);
  
  sfRenderWindow_display(window);
  
  sfRectangleShape_destroy(shapeTrans);
  
   while(sfRenderWindow_isOpen(window)){
      sfEvent event;
      while(sfRenderWindow_pollEvent(window, &event)){
        if(event.type==sfEvtClosed){
          destroy_Backg(bgMap);
          destroy_Text(title);
          destroy_Text(subtitle);
          destroy_Text(chronoScore);
          destroy_Text(yourChrono);
          destroy_MenuLose(menuL);
          sfRenderWindow_close(window);
          return STATE_EXIT;
        }
        if(event.mouseButton.button==sfMouseLeft && event.type == sfEvtMouseButtonReleased){
          if(inHitbox_Sprite(menuL->btnTryAgain->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
            destroy_Backg(bgMap);
            destroy_Text(title);
            destroy_Text(subtitle);
            destroy_Text(chronoScore);
            destroy_Text(yourChrono);
            destroy_MenuLose(menuL);
            return STATE_GAME;
          }
          if(inHitbox_Sprite(menuL->btnMenu->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
            destroy_Backg(bgMap);
            destroy_Text(title);
            destroy_Text(subtitle);
            destroy_Text(chronoScore);
            destroy_Text(yourChrono);
            destroy_MenuLose(menuL);
            return STATE_MENU;
          }
        }
      }
    }
  destroy_Backg(bgMap);
  destroy_Text(title);
  destroy_Text(subtitle);
  destroy_Text(chronoScore);
  destroy_Text(yourChrono);
  destroy_MenuLose(menuL);
  return STATE_EXIT;
}

/**
* @brief Loop of the menu to choose the character
*
* @param window Window where the menu is displayed
*
* @return STATE_GAME if a character is chosen, STATE_MENU if button Menu is pressed or STATE_EXIT if the window want to be closed
*/
int menuCharac_loop(sfRenderWindow *window){
  //Init cases, btn and Menu
  Backg *bgMenuC=initBackg(window,"./resources/others/Menubg.png", (sfVector2f){155,110}, 1227, 715);
  Button *btnLevel=initButton("./resources/others/btn.png",(sfVector2f){29,369},217,93, (sfVector2f){0.7,0.7}, (sfVector2f){126,90});
  Button *btnCharac1=initButton("./resources/others/choixPerso.png",(sfVector2f){4,52},121,310, (sfVector2f){0.5,0.5}, (sfVector2f){250,170});
  Button *btnCharac2=initButton("./resources/others/choixPerso.png",(sfVector2f){135,52},125,310, (sfVector2f){0.5,0.5}, (sfVector2f){410,170});
  Button *btnCharac3=initButton("./resources/others/choixPerso.png",(sfVector2f){261,52},138,310, (sfVector2f){0.5,0.5}, (sfVector2f){572,170});
  Button *btnCharac4=initButton("./resources/others/choixPerso.png",(sfVector2f){403,52},161,310, (sfVector2f){0.5,0.5}, (sfVector2f){741,170});
  
  MenuCharac *menuC=initMenuCharac(bgMenuC,btnLevel,btnCharac1,btnCharac2,btnCharac3,btnCharac4);

  sfText *title=create_Text("./resources/fonts/BagelFatOne.ttf", "Choose your character", (sfVector2f){1.5,1.5}, (sfVector2f){300,90}, sfWhite);


  sfRenderWindow_clear(window, sfBlack);
  sfRenderWindow_drawSprite(window,menuC->backg->spt,NULL);
  sfRenderWindow_drawText(window,title,NULL);
  sfRenderWindow_drawSprite(window,menuC->btnLevel->spt,NULL);
  sfRenderWindow_drawSprite(window,menuC->btnCharac1->spt,NULL);
  sfRenderWindow_drawSprite(window,menuC->btnCharac2->spt,NULL);
  sfRenderWindow_drawSprite(window,menuC->btnCharac3->spt,NULL);
  sfRenderWindow_drawSprite(window,menuC->btnCharac4->spt,NULL);
  sfRenderWindow_display(window);

  while(sfRenderWindow_isOpen(window)){
    sfEvent event;
    while(sfRenderWindow_pollEvent(window, &event)){
      if(event.type==sfEvtClosed || event.key.code==sfKeyEscape){
        destroy_Text(title);
        destroy_MenuCharac(menuC);
        sfRenderWindow_close(window);
        return STATE_EXIT;
      }
      if(event.mouseButton.button==sfMouseLeft && event.type == sfEvtMouseButtonReleased){
        if(inHitbox_Sprite(menuC->btnLevel->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
          destroy_Text(title);
          destroy_MenuCharac(menuC);
          return STATE_MENU;
        }
        if(inHitbox_Sprite(menuC->btnCharac1->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
          destroy_Text(title);
          destroy_MenuCharac(menuC);
          return STATE_GAME;
        }
        if(inHitbox_Sprite(menuC->btnCharac2->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y}) ){
          destroy_Text(title);
          destroy_MenuCharac(menuC);
          return STATE_GAME;
        }
        if(inHitbox_Sprite(menuC->btnCharac3->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
          destroy_Text(title);
          destroy_MenuCharac(menuC);
          return STATE_GAME;
        }
        if(inHitbox_Sprite(menuC->btnCharac4->spt,(sfVector2f){event.mouseButton.x, event.mouseButton.y})){
          destroy_Text(title);
          destroy_MenuCharac(menuC);
          return STATE_GAME;
        }
      }
    }
  }
  destroy_Text(title);
  destroy_MenuCharac(menuC);

  return STATE_EXIT;
}


