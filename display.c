//
// Created by eii on 2/4/25.
//

#include "display.h"
#include <stdio.h>
#include <stdlib.h>
#include <SFML/Graphics.h>

/**
* @brief Create and dimension a window before to return it
*
* @param title Name of the window created
* @param width Number pixels of the window's width created 
* @param height Number pixels of the window's height created
*
* @return Window created
*/
sfRenderWindow * create_Window(char *title, int width, int height){
    sfRenderWindow *window = NULL;
    sfVideoMode mode = {width, height, 32};
    window= sfRenderWindow_create(mode,title,sfResize | sfClose,NULL);
    if(window==NULL){
        fprintf(stderr,"Error : Could not create window\n");
        return NULL;
    }
    return window;
}

/**
* @brief Display the window with a background's color
*
* @param window Window displayed
* @param color Color of background
*/
void display_Window(sfRenderWindow * window, sfColor color){
  if(window==NULL){
    printf("Warning display_Window: Window NULL\n");
  }else{
    sfRenderWindow_clear(window, color);
    sfRenderWindow_display(window);
  }
}

/**
* @brief Free the allocated memory of the window
*
* @param window Window with an allocated memory
*/
void destroy_Window(sfRenderWindow *window){
  sfRenderWindow_destroy(window);
}

sfTexture *create_Texture(char *name){
    sfTexture *texture=sfTexture_createFromFile(name,NULL);
    if(texture==NULL) {
        fprintf(stderr,"Error : Could not create texture with %s\n",name);
        return NULL;
    }
    return texture;
}

/**
* @brief Free the allocated memory of the texture
*
* @param texture Texture with an allocated memory
*/
void destroy_Texture(sfTexture *texture){
  sfTexture_destroy(texture);
}

/**
* @brief 
*
* @param 
*
* @return 
*/
sfSprite *create_Sprite(sfTexture *texture, sfRenderWindow *window){
  if(texture==NULL || window==NULL){
    printf("Warning create_Sprite: parameter(s) NULL\n");
    return NULL;
  }else{
    sfSprite *sprite=sfSprite_create();
    sfSprite_setTexture(sprite,texture,sfTrue);
    if(sprite==NULL){
        fprintf(stderr,"Error : Could not create sprite\n");
        //sfRectangleShape_destroy(rect);
        sfRenderWindow_destroy(window);
        return NULL;
    }
  return sprite;
  }
}

/**
* @brief
*
* @param
*
* @return
*/
void display_Sprite(const sfSprite *sprite, sfRenderWindow *window, sfColor color){
  if(sprite==NULL || window==NULL){
    printf("Warning display_Sprite: parameter(s) NULL\n");
  }else{
    sfRenderWindow_clear(window, color);
    sfRenderWindow_drawSprite(window,sprite,NULL);
    sfRenderWindow_display(window);
  }
}

/**
* @brief 
*
* @param 
*
* @return 
*/
void display_Sprite2(const sfSprite *sprite,const sfSprite *sprite2, sfRenderWindow *window, sfColor color){
  if(sprite==NULL || window==NULL){
    printf("Warning display_Sprite: parameter(s) NULL\n");
  }else{
    sfRenderWindow_clear(window, color);
    sfRenderWindow_drawSprite(window,sprite2,NULL);
    sfRenderWindow_drawSprite(window,sprite,NULL);
    sfRenderWindow_display(window);
  }
}

/**
* @brief Free the allocated memory of the sprite
*
* @param sprite Sprite with an allocated memory
*/
void destroy_Sprite(sfSprite *sprite){
  sfSprite_destroy(sprite);
}

/**
* @brief 
*
* @param 
*
* @return 
*/
void set_Position_Sprite(sfSprite *sprite, sfVector2f vector){
    sfSprite_setPosition(sprite,vector);
}

/**
* @brief 
*
* @param 
*
* @return 
*/
void move_Position_Sprite(sfSprite *sprite, sfVector2f vector){
  if(sprite==NULL){
    printf("Warning move_Position_Sprite: sprite NULL\n");
  }else{
    int diffx=get_Position_Sprite(sprite).x-vector.x;
    int diffy=get_Position_Sprite(sprite).y-vector.y;
    int diffendx=1150-(get_Position_Sprite(sprite).x+vector.x);
    int diffendy=635-(get_Position_Sprite(sprite).y+vector.y);
    if (vector.x>=0 && vector.y>=0) {
      if (diffendx<0 && diffendy<0) {
        sfSprite_move(sprite,(sfVector2f){vector.x+diffendx,vector.y+diffendy});
      }
      else if (diffendx>=0 && diffendy<0) {
        sfSprite_move(sprite,(sfVector2f){vector.x,vector.y+diffendy});
      }else if (diffendx<0 && diffendy>=0) {
        sfSprite_move(sprite,(sfVector2f){vector.x+diffendx,vector.y});
      }else {
        sfSprite_move(sprite,(sfVector2f){vector.x,vector.y});
      }
    }else if (vector.x<0 && vector.y<0) {
      if (diffx<0 && diffy<0) {
        sfSprite_move(sprite,(sfVector2f){vector.x-diffx+75,vector.y-diffy+40});
      }
      else if (diffx>=0 && diffy<0) {
        sfSprite_move(sprite,(sfVector2f){vector.x,vector.y-diffy+40});
      }else if (diffx<0 && diffy>=0) {
        sfSprite_move(sprite,(sfVector2f){vector.x-diffx+75,vector.y});
      }else {
        sfSprite_move(sprite,(sfVector2f){vector.x,vector.y});
      }
    }else if (vector.x>=0 && vector.y<0) {
      if (diffendx<0 && diffy<0) {
        sfSprite_move(sprite,(sfVector2f){vector.x+diffendx,vector.y-diffy+40});
      }else if (diffendx<0 && diffy>=0) {
        sfSprite_move(sprite,(sfVector2f){vector.x+diffendx,vector.y});
      }else if (diffendx>=0 && diffy<0) {
        sfSprite_move(sprite,(sfVector2f){vector.x,vector.y-diffy+40});
      }else {
        sfSprite_move(sprite,(sfVector2f){vector.x,vector.y});
      }
    }else {
      if (diffx<0 && diffendy<0) {
        sfSprite_move(sprite,(sfVector2f){vector.x-diffx+75,vector.y+diffendy});
      }else if (diffx<0 && diffendy>=0) {
        sfSprite_move(sprite,(sfVector2f){vector.x-diffx+75,vector.y});
      }else if (diffx>=0 && diffendy<0) {
        sfSprite_move(sprite,(sfVector2f){vector.x,vector.y+diffendy});
      }else {
        sfSprite_move(sprite,(sfVector2f){vector.x,vector.y});
      }
    }


    if (diffx<0 || diffy<0) {
      if (diffx<0) {
        sfSprite_move(sprite,(sfVector2f){});
      }
    }
    sfSprite_move(sprite,vector);
  }
}

/**
* @brief 
*
* @param 
*
* @return 
*/
sfVector2f get_Position_Sprite(const sfSprite *sprite){
  if(sprite==NULL){
    printf("Warning get_Position_Sprite: sprite NULL\n");
    return (sfVector2f){0,0};
  }else{
    return sfSprite_getPosition(sprite);
  }
}

/**
* @brief 
*
* @param 
*
* @return 
*/
sfIntRect *create_IntRectangle(sfVector2f posInImage, int width, int height){
 sfIntRect *rectangle = (sfIntRect*)malloc(sizeof(sfIntRect));
 if(rectangle==NULL){
   fprintf(stderr,"Error : Could not allocatede memory to rectangle\n");
   return NULL;
 }
 set_IntRectangle(rectangle, posInImage, width, height);
 return rectangle;
}

/**
* @brief 
*
* @param 
*
* @return 
*/
void set_IntRectangle(sfIntRect *rectangle, sfVector2f posInImage, int width, int height){
  if(rectangle==NULL){
    printf("Warning set_IntRectangle: rectangle NULL\n");
  }else{
    rectangle->left = posInImage.x;
    rectangle->top = posInImage.y;
    rectangle->width = width;
    rectangle->height = height;
  }
}

/**
* @brief 
*
* @param 
*
* @return 
*/
void set_IntRectangle_To_Sprite(const sfIntRect *rectangle, sfSprite *sprite){
  if(rectangle==NULL || sprite==NULL){
    printf("Warning set_IntRectangle_To_Sprite: parameter(s) NULL\n");
  }else{
    sfSprite_setTextureRect(sprite,*rectangle);
  }
}

/**
* @brief 
*
* @param 
*
* @return 
*/
void set_IntRectangle_And_Sprite(sfIntRect *rectangle, sfVector2f posInImage, int width, int height, sfSprite *sprite){
  if(rectangle==NULL || sprite==NULL){
    printf("Warning set_IntRectangle_And_Sprite: parameter(s) NULL\n");
  }else{
    set_IntRectangle(rectangle, posInImage, width, height);
    set_IntRectangle_To_Sprite(rectangle, sprite);
  }
}

/**
* @brief Free the allocated memory of the IntRectangle
*
* @param rect IntRectangle with an allocated memory
*/
void destroy_IntRectangle(sfIntRect *rect){
  free(rect);
}

/**
* @brief 
*
* @param 
*
* @return 
*/
void reverse_Sprite(sfSprite *sprite){
  if(sprite==NULL){
    printf("Warning reverse_Sprite: sprite NULL\n");
  }else{
    sfSprite_setScale(sprite,(sfVector2f){-1,1});
  }
}

/**
* @brief 
*
* @param 
*
* @return 
*/
void normal_Sprite(sfSprite *sprite){
  if(sprite==NULL){
    printf("Warning normal_Sprite: sprite NULL\n");
  }else{
    sfSprite_setScale(sprite,(sfVector2f){1,1});
  }
}
