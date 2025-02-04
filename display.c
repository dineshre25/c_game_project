//
// Created by eii on 2/4/25.
//

#include "display.h"
#include <stdio.h>
#include <stdlib.h>
#include <SFML/Graphics.h>

/**
* @brief Creates and dimensions a window before returns it
*
* Decription....
*
* @param titre Description....
* @return Description...
*/
sfRenderWindow * create_Window(char *titre, int width, int height){
    sfRenderWindow *window = NULL;
    sfVideoMode mode = {width, height, 32};
    window= sfRenderWindow_create(mode,titre,sfResize | sfClose,NULL);
    if(window==NULL){
        fprintf(stderr,"Error : Could not create window\n");
        return NULL;
    }
    return window;
}

/**@brief
*
*/
void display_Window(sfRenderWindow * window, sfColor color){
    sfRenderWindow_clear(window, color);
    sfRenderWindow_display(window);
}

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

void destroy_Texture(sfTexture *texture){
  sfTexture_destroy(texture);
}


sfSprite *create_Sprite(sfTexture *texture, sfRenderWindow *window){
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

void display_Sprite(const sfSprite *sprite, sfRenderWindow *window, sfColor color){
    sfRenderWindow_clear(window, color);
    sfRenderWindow_drawSprite(window,sprite,NULL);
    sfRenderWindow_display(window);
}

void destroy_Sprite(sfSprite *sprite){
  sfSprite_destroy(sprite);
}

void set_Position_Sprite(sfSprite *sprite, sfVector2f vector){
    sfSprite_setPosition(sprite,vector);
}

void move_Position_Sprite(sfSprite *sprite, sfVector2f vector){
  sfSprite_move(sprite,vector);
}

/*sfVector2f get_Position_Sprite(sfSprite *sprite){
    sprite->getPosition();
}*/

sfIntRect *create_IntRectangle(sfVector2f posInImage, int width, int height){
 sfIntRect *rectangle = (sfIntRect*)malloc(sizeof(sfIntRect));
 if(rectangle==NULL){
   fprintf(stderr,"Error : Could not allocatede memory to rectangle\n");
   return NULL;
 }
 rectangle->left = posInImage.x;
 rectangle->top = posInImage.y;
 rectangle->width = width;
 rectangle->height = height;
 return rectangle;
}

void set_IntRectangle_To_Sprite(sfIntRect *rectangle, sfSprite *sprite){
    sfSprite_setTextureRect(sprite,*rectangle);
}

void destroy_IntRectangle(sfIntRect *rect){
  free(rect);
}