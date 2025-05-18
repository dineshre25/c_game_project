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
#include "../control/Camera.h"

// Characters and animations
void render_animation(Animation* panimation,sfVector2f position, sfTexture* ptexture, sfSprite* psprite, Camera* pcamera);
void render_animation_group(AnimationGroup* panimation_group, sfVector2f position, Camera *pcamera);
//void render_characters(Character* pcharacter, sfRenderWindow* pwindow, Point position);
void render_character(Character* pcharacter, Camera *pcamera);
void render_map(Map *m,Camera *c) ;
void render_hitbox(Hitbox* hit, Camera *pcamera);

#endif /* RENDERS_H_ */
