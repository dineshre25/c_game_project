//
// Created by eii on 2/4/25.
//

#ifndef DISPLAY_H
#define DISPLAY_H

#include <SFML/Graphics.h>

sfRenderWindow * create_Window(char *titre, int width, int height);
void display_Window(sfRenderWindow * window, sfColor color);
void destroy_Window(sfRenderWindow *window);

sfTexture *create_Texture(char *name);
void destroy_Texture(sfTexture *texture);

sfSprite *create_Sprite(sfTexture *texture, sfRenderWindow *window);
void display_Sprite(const sfSprite *sprite, sfRenderWindow *window, sfColor color);
void destroy_Sprite(sfSprite *sprite);


void set_Position_Sprite(sfSprite *sprite, sfVector2f vector); // remove vector by point of Eliott
void move_Position_Sprite(sfSprite *sprite, sfVector2f vector);// remove vector by point of Eliott
sfVector2f get_Position_Sprite(sfSprite *sprite); //no completed line81 // remove vector by point of Eliott

sfIntRect *create_IntRectangle(sfVector2f posInImage, int width, int height); // remove vector by point of Eliott
void set_IntRectangle_To_Sprite(sfIntRect *rectangle, sfSprite *sprite);
void destroy_IntRectangle(sfIntRect *rect);






#endif //DISPLAY_H
