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
 * This structure defines a hitbox using a point in the top left corner ('p'), the width,
 * and the heigth.
 */
typedef struct {
    Point * point;      //Point en haut à gauche
    float width;     //Largeur de la hitbox
    float heigth;      //Hauteur de la hitbox
}Hitbox;


// Constructors / Destructors

Hitbox * init_hitbox(Point *point, float w, float h);

void free_hitbox(Hitbox *hitbox);


// getters / setters

Point * get_point_hitbox(Hitbox * hitbox);

float get_width_hitbox(Hitbox * hitbox);

float get_heigth_hitbox(Hitbox * hitbox);

void set_point_hitbox(Hitbox * hitbox, Point * p);

void set_width_hitbox(Hitbox * hitbox, float width);

void set_heigth_hitbox(Hitbox * hitbox, float heigth);


// Methods

void copy_hitbox(Hitbox * src, Hitbox * dst);

typedef enum {
    NO_COLLISION = -1,
    INSIDE = 0,
    COLLISION_LEFT = 1,
    COLLISION_TOP = 2,
    COLLISION_RIGHT = 3,
    COLLISION_BOTTOM = 4,
} Collision_type;

int collision_left(Hitbox * hit_mobil, Hitbox * hit_fixed);
int collision_top(Hitbox * hit_mobil, Hitbox * hit_fixed);
int collision_right(Hitbox * hit_mobil, Hitbox * hit_fixed);
int collision_bottom(Hitbox * hit_mobil, Hitbox * hit_fixed);
int collision(Hitbox * hit_mobil, Hitbox * hit_fixed);


// Developper

void print_hitbox(Hitbox * hitbox);


#endif //HITBOX_H
