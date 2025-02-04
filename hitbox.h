//
// Created by parallels on 2/4/25.
//

#ifndef HITBOX_H
#define HITBOX_H

#include "point.h"

typedef struct {
    char * name;
    Point * p;
    Point * q;
}Hitbox;

Hitbox * init_hitbox(char *n, Point *p, Point *q);

Hitbox * init_hitbox_from(char *n, Hitbox * h);

int get_all_points_hitbox(Hitbox * h);

int free_hitbox(Hitbox *h);

/*
int copy_hitbox(Hitbox * h1, Hitbox * h2);

int collision_hitbox(Hitbox * h1, Hitbox * h2);
*/




#endif //HITBOX_H
