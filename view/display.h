//
// Created by eii on 2/4/25.
//

#ifndef DISPLAY_H_
#define DISPLAY_H_

#include <SFML/Graphics.h>

#include "../core/core_includes.h"
#include "../view/functions_utils.h"
#include "../core/Map.h"

// Reffer to those types when outside of display.h
#define WINDOW sfRenderWindow
#define TEXTURE sfTexture
#define SPRITE sfSprite


// Window
sfRenderWindow * create_Window(char *title, int width, int height);
void display_Window(sfRenderWindow * window, sfColor color);
sfVector2u get_sizeWindow(sfRenderWindow * window);
void display_sizeWindow(sfRenderWindow * window);
void destroy_Window(sfRenderWindow *window);

// Texture
sfTexture *create_Texture(char *name);
sfVector2u get_sizeTexture(const sfTexture * texture);
void set_SpriteFullscreen(sfRenderWindow * window, sfSprite *sprite);
void destroy_Texture(sfTexture *texture);

// Sprite
sfSprite *create_Sprite(sfTexture *texture);
void display_Sprite(const sfSprite *sprite, sfRenderWindow *window, sfColor color);
void display_Sprite2(const sfSprite *sprite,const sfSprite *sprite2, sfRenderWindow *window, sfColor color);
void display_sizeSprite(sfSprite * sprite);
void destroy_Sprite(sfSprite *sprite);

sfVector2f get_sizeSprite(const sfSprite * sprite);
void center_Sprite(sfRenderWindow *window, sfSprite *sprite);
void set_Position_Sprite(sfSprite *sprite, sfVector2f vector); 
void move_Position_Sprite(sfSprite *sprite, sfVector2f vector);
int inHitbox_Sprite(sfSprite * sprite, sfVector2f vect);
int has_IntRect(sfSprite *sprite);
sfVector2f get_Position_Sprite(const sfSprite *sprite);

sfIntRect *create_IntRectangle(sfVector2f posInImage, int width, int height);
sfVector2u get_sizeIntRect(const sfSprite *sprite);
void set_IntRectangle(sfIntRect *rectangle, sfVector2f posInImage, int width, int height);
void set_IntRectangle_To_Sprite(const sfIntRect *rectangle, sfSprite *sprite);
void set_IntRectangle_And_Sprite(sfIntRect *rectangle, sfVector2f posInImage, int width, int height, sfSprite *sprite);
void destroy_IntRectangle(sfIntRect *rect);

void reverse_Sprite(sfSprite *sprite);
void normal_Sprite(sfSprite *sprite);

void test_hitbox(sfRenderWindow *window, sfSprite *sprite);// USELESS



// Characters and animations
void render_animation(Animation* panimation, sfRenderWindow* pwindow, Point position);
void render_animationGroup(AnimationGroup* panimation_group, sfRenderWindow* pwindow, Point position);
void render_character(Character* pcharacter, sfRenderWindow* pwindow, Point position);
void render_map(Map *m , sfRenderWindow* window);

int *add_TabT(sfTexture **tab, sfTexture *texture, int *nbTab);// Nothing to do here
int *add_TabS(sfSprite **tab, sfSprite *sprite, int *nbTab);// Nothing to do here
int *add_TabR(sfIntRect **tab, sfIntRect *rect, int *nbTab);// Nothing to do here

void destroy_TabT(sfTexture **tab, int *nbTab);// Nothing to do here
void destroy_TabS(sfSprite **tab, int *nbTab);// Nothing to do here
void destroy_TabR(sfIntRect **tab, int *nbTab);// Nothing to do here


#endif /* DISPLAY_H_ */
