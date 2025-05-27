//
// Created by eii on 2/4/25.
//

#ifndef RENDERS_H_
#define RENDERS_H_

#include <SFML/Graphics.h>

#include "../core/debug.h"
#include "menu.h"
#include "../core/core_includes.h"
#include "../view/functions_utils.h"
#include "../core/Map.h"ù
#include "../core/Game_info.h"


// Characters and animations
void render_animation(Animation* panimation, sfVector2f position, sfRenderWindow* pwindow, float scale, sfTexture* ptexture, sfSprite* psprite);
void render_animation_group(AnimationGroup* panimation_group, sfVector2f position, sfRenderWindow* pwindow, float scale);
//void render_characters(Character* pcharacter, sfRenderWindow* pwindow, Point position);
void render_character(Character* pcharacter, sfVector2f position, sfRenderWindow* pwindow, float scale);
void render_map(Map *m, sfRenderWindow* pwindow, Point *pview_center, float scale, sfVector2f ref);
void render_hitbox(Hitbox* hit, sfVector2f position, sfRenderWindow* pwindow, float scale);

#endif /* RENDERS_H_ */
