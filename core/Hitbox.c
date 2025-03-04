//
// Created by parallels on 2/4/25.
//

#include "Hitbox.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ERROR_INT_MALLOC -2
#define ERROR_INT_OBJECT -3


// Constructors / Destructors



/**
 * @brief Initializes a rectangular hitbox from a starting point.
 *
 * Creates a hitbox with specified length and width, anchored at a given point.
 * Allocates memory for the hitbox and its reference point.
 *
 * @param point The top-left corner of the hitbox.
 * @param w The width of the hitbox.
 * @param h The heigth of the hitbox.
 * @return A pointer to the new hitbox, or NULL if allocation fails or if point is NULL.
 */
Hitbox * init_hitbox(Point *point, float w, float h) {
      if (point == NULL) {
            printf("init_hitbox - null point\n");
            return NULL;
      }

      Hitbox * hitbox = (Hitbox *)malloc(sizeof(Hitbox));
      if (hitbox == NULL) {
            fprintf(stderr, "init_hitbox - malloc failure\n");
            return NULL;
      }

      hitbox->point = point;
      hitbox->width = w;
      hitbox->heigth = h;

 return hitbox;
}

/**
 * @brief Frees the memory allocated for a hitbox.
 *
 * This function frees the memory of the hitbox structure and the associated point.
 * If the hitbox pointer is NULL, a warning is printed and the function returns without doing anything.
 *
 * @param hitbox Pointer to the hitbox to be freed.
 */
void free_hitbox(Hitbox *hitbox) {
 if(hitbox == NULL) {
  printf("free_hitbox - null hitbox\n");
  return;
 }
 free(hitbox);
}



// getters / setters

/**
 * @brief Retrieves the point associated with a hitbox.
 *
 * @param hitbox Pointer to the hitbox.
 * @return Point* Pointer to the hitbox's point, or NULL if the hitbox is NULL.
 */
Point * get_point_hitbox(Hitbox * hitbox) {
      if(hitbox == NULL) {
            printf("get_point_Hitbox - null hitbox\n");
            return NULL;
      }
      return hitbox->point;
}

/**
 * @brief Retrieves the width of a hitbox.
 *
 * @param hitbox Pointer to the hitbox.
 * @return The width of the hitbox, or 999 if the hitbox is NULL.
 */
float get_width_hitbox(Hitbox * hitbox) {
      if(hitbox == NULL) {
            printf("get_width_hitbox - null hitbox\n");
            return FLT_MAX;
      }
      return hitbox->width;
}

/**
 * @brief Retrieves the heigth of a hitbox.
 *
 * @param hitbox Pointer to the hitbox.
 * @return The heigth of the hitbox, or 999 if the hitbox is NULL.
 */
float get_heigth_hitbox(Hitbox * hitbox) {
 if(hitbox == NULL) {
  printf("get_heigth_hitbox - null hitbox\n");
  return FLT_MAX;
 }
 return hitbox->heigth;
}

/**
 * @brief Set new point to a hitbox
 *
 *
 * @param hitbox
 * @param p
 */
void set_point_hitbox(Hitbox * hitbox, Point * p) {
 if(hitbox == NULL) {
  printf("set_point_hitbox - null hitbox\n");
  return;
 }
 hitbox->point->x = p->x;
 hitbox->point->y = p->y;
}

/**
 * @brief Set new width to a hitbox
 *
 * @param hitbox
 * @param width
 */
void set_width_hitbox(Hitbox * hitbox, float width) {
 if(hitbox == NULL) {
  printf("set_width_hitbox - null hitbox\n");
  return;
 }
 hitbox->width = width;
}

/**
 * @brief Set new heigth to a hitbox
 *
 * @param hitbox
 * @param heigth
 */
void set_heigth_hitbox(Hitbox * hitbox, float heigth) {
 if(hitbox == NULL) {
  printf("set_width_hitbox - null hitbox\n");
  return;
 }
 hitbox->heigth = heigth;
}


// Methods

/**
 * @brief Copies the properties of one hitbox to another.
 *
 * @param src Pointer to the source hitbox.
 * @param dst Pointer to the destination hitbox.
 */
void copy_hitbox(Hitbox * src, Hitbox * dst) {
 if(src == NULL || dst == NULL) {
  printf("copy_hitbox - at least one hitbox is null\n");
  return;
 }
 copy_point(src->point, dst->point);
 dst->width = src->width;
 dst->heigth = src->heigth;
}

/**
 * @brief Checks for a collision between two hitboxes.
 *
 * @param target Pointer to the first hitbox.
 * @param source Pointer to the second hitbox.
 * @return -1 if no collision, 0 if source is inside target, 1 if source collides target on the left
 *  2 if source collides target on the top, 3 if source collides target on the rigth and 4 if source
 *  collides target on the bottom.
 *         If either pointer is NULL, returns an error (INT_MAX).
 */
int collision(Hitbox * target, Hitbox * source) {
 if(target == NULL || source == NULL) {
  printf("collision - at least one of hitbox is null\n");
  return INT_MAX;
 }


 //Collision x
 int collision_x = 0;
 if(source->point->x - target->point->x >= 0 && distance_x(target->point, source->point) <= get_width_hitbox(target)) {
  collision_x = 1;
 }
 if(source->point->x - target->point->x <= 0 && distance_x(target->point, source->point) <= get_width_hitbox(source)) {
  collision_x = 1;
 }

 //Collision y
 int collision_y = 0;
 if(source->point->y - target->point->y >= 0 && distance_y(target->point, source->point) <= source->heigth) {
  collision_y = 1;
 }
 if(source->point->y - target->point->y <= 0 && distance_y(target->point, source->point) <= target->heigth) {
  collision_y = 1;
 }



 // Inside
 if(target->point->x <= source->point->x && distance_x(get_point_Hitbox(target), get_point_Hitbox(source)) < get_width_hitbox(target)
        && target->point->y >= source->point->y && distance_y(get_point_Hitbox(target), get_point_Hitbox(source)) < get_heigth_hitbox(target)) {
  return INSIDE;
 }

 // Collision left
 if(target->point->x >= source->point->x && distance_x(get_point_Hitbox(target), get_point_Hitbox(source)) == get_width_hitbox(source) && collision_y) {
  return COLLISION_LEFT;
 }
 // Collision up
 if(target->point->y <= source->point->y && distance_y(get_point_Hitbox(target), get_point_Hitbox(source)) == get_heigth_hitbox(source) && collision_x) {
  return COLLISION_TOP;
 }
 // Collision right
 if(target->point->x <= source->point->x && distance_x(get_point_Hitbox(target), get_point_Hitbox(source)) == get_width_hitbox(target) && collision_y) {
  return COLLISION_RIGHT;
 }
 // Collision down
 if(target->point->y >= source->point->y && distance_y(get_point_Hitbox(target), get_point_Hitbox(source)) == get_heigth_hitbox(target) && collision_x) {
  return COLLISION_BOTTOM;
 }

 // No collision
 return -1;
}

// Developper

/**
 * @brief Print in the terminal the coordinates of a hitbox.
 *
 * Prints the four corner points of the given hitbox, assuming it is centered
 * on its reference point with specified length and width.
 *
 * @param hit Pointer to the hitbox to print in terminal.
 */
void print_hitbox(Hitbox * hit) {
 if(hit == NULL) {
  printf("print_hitbox - null hitbox\n");
  return;
 }

 //Calcul des coordonnées des 4 points de la hitbox
 //Haut gauche
 float p1_X = hit->point->x;
 float p1_Y = hit->point->y;
 //Haut droit
 float p2_X = hit->point->x + hit->width;
 float p2_Y = hit->point->y;
 //Bas droit
 float p3_X = hit->point->x + hit->width;
 float p3_Y = hit->point->y - hit->heigth;
 //Bas gauche
 float p4_X = hit->point->x;
 float p4_Y = hit->point->y - hit->heigth;

 //Affichage de la hitbox
 printf("Hitbox :\n");
 printf("\tPoint 1 : (%0.2f, %0.2f)\n", p1_X, p1_Y);
 printf("\tPoint 2 : (%0.2f, %0.2f)\n", p2_X, p2_Y);
 printf("\tPoint 3 : (%0.2f, %0.2f)\n", p3_X, p3_Y);
 printf("\tPoint 4 : (%0.2f, %0.2f)\n", p4_X, p4_Y);
}

