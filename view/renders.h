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
#include "../core/Map.h"
#include "../core/Game_info.h"

// Characters and animations
void render_animation(Animation* panimation, sfRenderWindow* pwindow, Point position, sfTexture* ptexture, sfSprite* psprite);
void render_animation_group(AnimationGroup* panimation_group, sfRenderWindow* pwindow, Point position);
void render_character(Character* pcharacter, sfRenderWindow* pwindow, Point position);
void render_characters(Character* pcharacter, sfRenderWindow* pwindow, Point position);
//void render_to_window(Animation* panimation, sfVector2f pos, sfRenderWindow* pwindow);
void render_map(Map *m , sfRenderWindow* window);
void render_hitbox(sfRenderWindow* pwindow, Hitbox* hit);

#endif /* RENDERS_H_ */
