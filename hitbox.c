//
// Created by parallels on 2/4/25.
//

#include "hitbox.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief Initialise a hitbox from two points.
 *
 * @param n name of the initialised hitbox
 * @param p the first point
 * @param q the second point
 * @return the new hitbox that has just been initialised from two points.
 */
Hitbox * init_hitbox(Point *p, int l, int w) {
 Hitbox * h = (Hitbox *)malloc(sizeof(Hitbox));
 if(h == NULL) {
  fprintf(stderr,"init_hitbox - malloc failure\n");
  return NULL;
 }
 if(p == NULL) {
  printf("init_hitbox - null point\n");
  free(h);
  return NULL;
 }
 h->p = p;
 h->length = l;
 h->width = w;
 return h;
}

/**
 * @brief initialise a hitbox from an existing hitbox.
 *
 * @param n name of the initialised hitbox
 * @param h_src existing hitbox before initialisation
 * @return the new hitbox that has just been initialized or NULL if h_src is null or if malloc fails.
 */

/*
Hitbox * init_hitbox_from(char *n, Hitbox * h_src) {
 if(h_src == NULL) {
  printf("init_hitbox_from - null hitbox\n");
  return NULL;
 }
 Hitbox * newHitbox = (Hitbox *)malloc(sizeof(Hitbox));
 if(newHitbox == NULL) {
  fprintf(stderr,"init_hitbox - malloc failure\n");
  return NULL;
 }
 newHitbox->name = n;
 newHitbox->p = h_src->p;
 newHitbox->q = h_src->q;
 return newHitbox;
}
*/

/**
 * @brief Display of the coordinates of the four points forming the hitbox.
 *
 * Calculate the coordinates of the two non-constructor points in the hitbox
 * from the constructor points, then display them.
 *
 * @param h
 * @return 0 if the display is successful, -1 otherwise.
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
 * @brief Free up memory space of a hitbox.
 *
 * @param h
 * @return 0 if free is successful, -1 otherwise.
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
