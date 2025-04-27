//
// Created by parallels on 2/4/25.
//

#ifndef TIMER_H_
#define TIMER_H_

/*#include <stdint.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>*/

#include "Game_info.h"


/**
 * @struct Timer
 * @brief Represents a rectangular hitbox for collision detection.
 *
 * This structure defines a timer and basic start-stop-reset methods
 * to display a time on the screen.
 */
typedef struct {
    Point * time;      //Point en haut à gauche
    float width;     //Largeur de la hitbox
    float height;      //Hauteur de la hitbox
}Timer;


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

//unsigned char test_collision(Hitbox * hit1, Hitbox * hit2);

/*int collision_left(Hitbox * hit_mobil, Hitbox * hit_fixed);     //
int collision_top(Hitbox * hit_mobil, Hitbox * hit_fixed);
int collision_right(Hitbox * hit_mobil, Hitbox * hit_fixed);
int collision_bottom(Hitbox * hit_mobil, Hitbox * hit_fixed);
int collision(Hitbox * hit_mobil, Hitbox * hit_fixed);*/
// I think find collison is more concise than the above 5 functions.
uint8_t find_collision(Hitbox* hit1, Hitbox* hit2);

// Developper

void print_hitbox(Hitbox * hitbox);


#endif /* TIMER_H_ */
