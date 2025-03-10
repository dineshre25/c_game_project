//
// Created by parallels on 3/10/25.
//

#ifndef COLLISION_H
#define COLLISION_H

#include "Point.h"
#include "Hitbox.h"
#include "AnimationGroup.h"
#include "Game_info.h"
#include "Character.h"
#include "../control/Level.h"

typedef struct {
    int left;
    int top;
    int right;
    int bottom;
}Collision;

Collision * init_collision();

int collision(Hitbox * hit1, Hitbox * hit2);

int collision_character(Character * character, Level * plevel);

#endif //COLLISION_H
