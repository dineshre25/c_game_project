//
// Created by parallels on 2/4/25.
//

#ifndef HITBOX_H
#define HITBOX_H

#include "point.h"

typedef struct {
    Point * p;
    int length;
    int width;
}Hitbox;

Hitbox * init_hitbox(Point *p, int l, int w);

Hitbox * init_square_hitbox(Point *p, int l);

Hitbox * init_hitbox_from(Hitbox * h);

void display_hitbox(Hitbox * h);

void free_hitbox(Hitbox *h);

/*
int copy_hitbox(Hitbox * h1, Hitbox * h2);

int collision_hitbox(Hitbox * h1, Hitbox * h2);
*/




#endif //HITBOX_H
