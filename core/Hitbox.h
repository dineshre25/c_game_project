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

Hitbox * init_hitbox(Point *p, int l, int w);

void free_hitbox(Hitbox *h);


// getters / setters

Point * get_point_Hitbox(Hitbox * h);

float get_length_hitbox(Hitbox * h);

float get_width_hitbox(Hitbox * h);


// Methods

void copy_hitbox(Hitbox * src, Hitbox * dst);

int collision_hitbox(Hitbox * h1, Hitbox * h2);


// Developper

void print_hitbox(Hitbox * h);


#endif //HITBOX_H
