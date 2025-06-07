//
// Created by eii on 2/4/25.
//

#ifndef RENDERS_H_
#define RENDERS_H_

#include <SFML/Graphics.h>

#include "../core/debug.h"
#include "menu.h"
#include "../core/core_includes.h"
#include "../core/Map.h"
#include "../core/Game_info.h"


// Characters and animations
void render_animation(Animation* panimation, sfVector2f position, sfRenderWindow* pwindow, float scalex, float scaley, int dirx, sfTexture* ptexture, sfSprite* psprite, int debug);
void render_animation_group(AnimationGroup* panimation_group, sfVector2f position, sfRenderWindow* pwindow, float scalex, float scaley, int debug);
//void render_characters(Character* pcharacter, sfRenderWindow* pwindow, Point position);
void render_character(Character* pcharacter, sfVector2f position, sfRenderWindow* pwindow, float scale, int debug);
void render_map(Map *m, sfRenderWindow* pwindow, Point *pview_center, float scale, sfVector2f ref, int debug);
void render_hitbox(Hitbox* hit, sfVector2f position, sfRenderWindow* pwindow, float scale, int debug);

#endif /* RENDERS_H_ */
