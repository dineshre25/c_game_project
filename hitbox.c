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
Hitbox * init_hitbox(char *n, Point *p, Point *q) {
 Hitbox * h = (Hitbox *)malloc(sizeof(Hitbox));
 if(h == NULL) {
  fprintf(stderr,"init_hitbox - malloc failure\n");
  return NULL;
 }
 if(p == NULL || q == NULL) {
  printf("init_hitbox - at least one point is null\n");
  free(h);
  return NULL;
 }
 h->name = strdup(n); //Alloue la mémoire nécessaire et copie la valeur de n
 if(h->name == NULL) {
  fprintf(stderr, "init_hitbox - malloc failure\n");
  free(h);
  return NULL;
 }
 h->p = p;
 h->q = q;
 return h;
}

/**
 * @brief initialise a hitbox from an existing hitbox.
 *
 * @param n name of the initialised hitbox
 * @param h_src existing hitbox before initialisation
 * @return the new hitbox that has just been initialized or NULL if h_src is null or if malloc fails.
 */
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

/**
 * @brief Display of the coordinates of the four points forming the hitbox.
 *
 * Calculate the coordinates of the two non-constructor points in the hitbox
 * from the constructor points, then display them.
 *
 * @param h
 * @return 0 if the display is successful, -1 otherwise.
 */
int get_all_points_hitbox(Hitbox * h) {
 if(h == NULL) {
  printf("get_all_points_hitbox - null hitbox\n");
  return -1;
 }

 //Calcul des coordonnées des 2 autres points de la hitbox
 int p3_X = h->p->x;
 int p3_Y = h->q->y;
 int p4_X = h->q->x;
 int p4_Y = h->p->y;

 //Affichage de la hitbox
 printf("Hitbox %s :\n", h->name);
 printf("\tPoint 1 : (%d, %d)\n", h->p->x, h->p->y);
 printf("\tPoint 2 : (%d, %d)\n", h->q->x, h->q->y);
 printf("\tPoint 3 : (%d, %d)\n", p3_X, p3_Y);
 printf("\tPoint 4 : (%d, %d)\n", p4_X, p4_Y);
 return 0;
}

/**
 * @brief Free up memory space of a hitbox.
 *
 * @param h
 * @return 0 if free is successful, -1 otherwise.
 */
int free_hitbox(Hitbox *h) {
 if(h == NULL) {
  printf("free_hitbox - null hitbox\n");
  return -1;
 }
 //Libérer les points avec vérification
 int test = 0;
 if(h->p != NULL) test += free_point(h->p);
 if(h->q != NULL) test += free_point(h->q);

 if(test != 0) {
  printf("free_hitbox - at least one of free point fail\n");
  return -1;
 }

 free(h->name);
 free(h);
 return 0;
}

/*
int copy_hitbox(Hitbox * h1, Hitbox * h2);

int collision_hitbox(Hitbox * h1, Hitbox * h2);
*/
