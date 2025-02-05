//
// Created by parallels on 2/4/25.
//

#include "hitbox.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Initializes a rectangular hitbox from a starting point.
 *
 * Creates a hitbox with specified length and width, anchored at a given point.
 * Allocates memory for the hitbox and its reference point.
 *
 * @param p The top-left corner of the hitbox.
 * @param l The length of the hitbox.
 * @param w The width of the hitbox.
 * @return A pointer to the new hitbox, or NULL if allocation fails or if p is NULL.
 */

Hitbox * init_hitbox(Point *p, int l, int w) {
 if (p == NULL) {
  printf("init_hitbox - null point\n");
  return NULL;
 }

 Hitbox * h = (Hitbox *)malloc(sizeof(Hitbox));
 if (h == NULL) {
  fprintf(stderr, "init_hitbox - malloc failure\n");
  return NULL;
 }

 h->p = (Point *)malloc(sizeof(Point));
 if (h->p == NULL) {
  fprintf(stderr, "init_hitbox - malloc failure for point\n");
  free(h);
  return NULL;
 }

 // Copier les coordonnées du point
 h->p->x = p->x;
 h->p->y = p->y;

 h->length = l;
 h->width = w;

 return h;
}

/**
 * @brief Initializes a square hitbox from a starting point.
 *
 * Creates a square hitbox with the given side length, anchored at a specified point.
 * Allocates memory for the hitbox and its reference point.
 *
 * @param p The top-left corner of the square hitbox.
 * @param l The side length of the square.
 * @return A pointer to the new hitbox, or NULL if allocation fails or if p is NULL.
 */

Hitbox * init_square_hitbox(Point *p, int l) {
 if (p == NULL) {
  printf("init_hitbox - null point\n");
  return NULL;
 }

 Hitbox * h = (Hitbox *)malloc(sizeof(Hitbox));
 if (h == NULL) {
  fprintf(stderr, "init_hitbox - malloc failure\n");
  return NULL;
 }

 h->p = (Point *)malloc(sizeof(Point));
 if (h->p == NULL) {
  fprintf(stderr, "init_hitbox - malloc failure for point\n");
  free(h);
  return NULL;
 }

 // Copier les coordonnées du point
 h->p->x = p->x;
 h->p->y = p->y;

 h->length = l;
 h->width = l;

 return h;
}


/**
 * @brief Initializes a new hitbox by copying an existing hitbox.
 *
 * This function creates a new hitbox by duplicating the data from an existing hitbox.
 * It dynamically allocates memory for both the hitbox structure and its associated point.
 *
 * @param h_src Pointer to the existing hitbox to copy.
 * @return A pointer to the newly created hitbox, or NULL if h_src is NULL
 *         or if memory allocation fails.
 */

Hitbox * init_hitbox_from(Hitbox * h_src) {
 if (h_src == NULL) {
  printf("init_hitbox_from - null hitbox\n");
  return NULL;
 }

 Hitbox * newHitbox = (Hitbox *)malloc(sizeof(Hitbox));
 if (newHitbox == NULL) {
  fprintf(stderr, "init_hitbox_from - malloc failure\n");
  return NULL;
 }

 // Allouer la mémoire pour le point
 newHitbox->p = (Point *)malloc(sizeof(Point));
 if (newHitbox->p == NULL) {
  fprintf(stderr, "init_hitbox_from - malloc failure for point\n");
  free(newHitbox); // Libérer la mémoire de la hitbox pour éviter une fuite
  return NULL;
 }

 // Copier les données du point
 copy_point(h_src->p, newHitbox->p);

 // Copier les dimensions
 newHitbox->length = h_src->length;
 newHitbox->width = h_src->width;

 return newHitbox;
}


/**
 * @brief Displays the coordinates of a hitbox.
 *
 * Prints the four corner points of the given hitbox, assuming it is centered
 * on its reference point with specified length and width.
 *
 * @param h Pointer to the hitbox to display.
 */

void display_hitbox(Hitbox * h) {
 if(h == NULL) {
  printf("get_all_points_hitbox - null hitbox\n");
  return;
 }

 //Calcul des coordonnées des 4 points de la hitbox
 //Haut gauche
 int p1_X = h->p->x - h->length/2;
 int p1_Y = h->p->y + h->width/2;
 //Haut droit
 int p2_X = h->p->x + h->length/2;
 int p2_Y = h->p->y + h->width/2;
 //Bas droit
 int p3_X = h->p->x + h->length/2;
 int p3_Y = h->p->y - h->width/2;
 //Bas gauche
 int p4_X = h->p->x - h->length/2;
 int p4_Y = h->p->y - h->width/2;

 //Affichage de la hitbox
 printf("Hitbox :\n");
 printf("\tPoint 1 : (%d, %d)\n", p1_X, p1_Y);
 printf("\tPoint 2 : (%d, %d)\n", p2_X, p2_Y);
 printf("\tPoint 3 : (%d, %d)\n", p3_X, p3_Y);
 printf("\tPoint 4 : (%d, %d)\n", p4_X, p4_Y);
}

/**
 * @brief Frees the memory allocated for a hitbox.
 *
 * This function frees the memory of the hitbox structure and the associated point.
 * If the hitbox pointer is NULL, a warning is printed and the function returns without doing anything.
 *
 * @param h Pointer to the hitbox to be freed.
 */

void free_hitbox(Hitbox *h) {
 if(h == NULL) {
  printf("free_hitbox - null hitbox\n");
  return;
 }
 //Libérer le point
 free_point(h->p);
 free(h);
}

/*
int copy_hitbox(Hitbox * h1, Hitbox * h2);

int collision_hitbox(Hitbox * h1, Hitbox * h2);
*/
