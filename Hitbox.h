//
// Created by parallels on 2/4/25.
//

#ifndef HITBOX_H
#define HITBOX_H

#include "Point.h"

/**
 * @struct Hitbox
 * @brief Represents a rectangular hitbox for collision detection.
 *
 * This structure defines a hitbox using a center point (`p`), half the length (`length`),
 * and half the width (`width`).
 */
typedef struct {
    Point * p;      //Point central de la hitbox
    int length;     //Demi-longueur de la hitbox
    int width;      //Demi-largeur de la hitbox
}Hitbox;

Hitbox * init_hitbox(Point *p, int l, int w);

Hitbox * init_square_hitbox(Point *p, int l);

Hitbox * init_hitbox_from(Hitbox * h);

Point * get_point_Hitbox(Hitbox * h);

int get_length_hitbox(Hitbox * h);

int get_width_hitbox(Hitbox * h);

void display_hitbox(Hitbox * h);

void free_hitbox(Hitbox *h);

void copy_hitbox(Hitbox * src, Hitbox * dst);

int collision_hitbox(Hitbox * h1, Hitbox * h2);





#endif //HITBOX_H
