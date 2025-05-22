//
// Created by parallels on 2/4/25.
//

#ifndef HITBOX_H
#define HITBOX_H

#include <stdint.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Game_info.h"
#include "debug.h"
#include "Point.h"

/*
 * Notre axe y est inversé (vers le haut) par rapport à celui de la fenetre (vers le bas)
 * Il faut donc inverser top et bottom ? TODO (work in progress)
 */
#define COLLIDE_NONE (uint8_t)0x0
#define COLLIDE_TOP (uint8_t)0x1
//#define COLLIDE_TOP 4
#define COLLIDE_RIGHT (uint8_t)0x2
#define COLLIDE_BOTTOM (uint8_t)0x4
//#define COLLIDE_BOTTOM 1
#define COLLIDE_LEFT (uint8_t)0x8

#define COLLISION_TOLERANCE 0.1

/**
 * @struct Hitbox
 * @brief Represents a rectangular hitbox for collision detection.
 *
 * This structure defines a hitbox using a point in the top left corner
 * (it is a reference so it is not deleted when the Hitbox is deleted),
 * the width, and the heigth.
 */
typedef struct {
    Point * point;      //Point en haut à gauche
    float width;     //Largeur de la hitbox
    float height;      //Hauteur de la hitbox
}Hitbox;


// Constructors / Destructors

Hitbox * init_hitbox(Point *point, float w, float h);

void free_hitbox(Hitbox *hitbox);


// Getters / setters

Point * get_point_hitbox(Hitbox * hitbox);

float get_width_hitbox(Hitbox * hitbox);

float get_heigth_hitbox(Hitbox * hitbox);

void set_point_hitbox(Hitbox * hitbox, Point * p);

void set_width_hitbox(Hitbox * hitbox, float width);

void set_heigth_hitbox(Hitbox * hitbox, float heigth);


// Methods

void copy_hitbox(Hitbox * src, Hitbox * dst);

//unsigned char test_collision(Hitbox * hit1, Hitbox * hit2);

/*int collision_left(Hitbox * hit_mobil, Hitbox * hit_fixed);     //
int collision_top(Hitbox * hit_mobil, Hitbox * hit_fixed);
int collision_right(Hitbox * hit_mobil, Hitbox * hit_fixed);
int collision_bottom(Hitbox * hit_mobil, Hitbox * hit_fixed);
int collision(Hitbox * hit_mobil, Hitbox * hit_fixed);*/
// I think find collison is more concise than the above 5 functions.
uint8_t find_collision(Hitbox* hit1, Hitbox* hit2);
uint8_t find_collision3(Hitbox* hit1, Hitbox* hit2);

// Developper

void print_hitbox(Hitbox * hitbox);


#endif //HITBOX_H
