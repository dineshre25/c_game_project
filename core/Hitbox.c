//
// Created by parallels on 2/4/25.
//

#include "Hitbox.h"

#include <stdbool.h>
#include <SFML/Graphics.h>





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
      hitbox->height = h;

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
    //free_point(hitbox->point);
    free(hitbox);
}



// Getters / setters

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
    return hitbox->height;
}

/**
 * @brief Set new point to a hitbox
 *
 *
 * @param hitbox
 * @param p
 */
void set_point_hitbox(Hitbox * hitbox, Point * p) {
    if (hitbox == NULL) {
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
    if (hitbox == NULL) {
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
    if (hitbox == NULL) {
        printf("set_width_hitbox - null hitbox\n");
        return;
    }
    hitbox->height = heigth;
}


// Methods

/**
 * @brief Copies the properties of one hitbox to another.
 *
 * @param src Pointer to the source hitbox.
 * @param dst Pointer to the destination hitbox.
 */
void copy_hitbox(Hitbox * src, Hitbox * dst) {
    if (src == NULL || dst == NULL) {
        printf("copy_hitbox - at least one hitbox is null\n");
        return;
    }
    copy_point(src->point, dst->point);
    dst->width = src->width;
    dst->height = src->height;
}

/**
 * @brief
 * Everything is given in reference of hit 1
 * @return
 * Returns 0 if no collision
 * , 1 if collision on left-bottom corner
 * , 2 if collision on left-up corner
 * , 3 if collision on right-up corner
 * , 4 if collision on right-bottom corner
 */
/*unsigned char test_collision(Hitbox * hit1, Hitbox * hit2){
    if (hit1==NULL || hit2==NULL){
        return 0;
    }

    float dx=hit2->point->x-hit1->point->x;
    float dy=hit2->point->y-hit1->point->y;
    float dx_min=(hit2->width-hit1->width)/2;

    float dy_min=(hit2->height-hit1->height)/2;
    if (fabs(dx)<=dx_min && fabs(dy)<=dy_min){// Collision if collide x axis if |x2-x1|<=(w1+w2)/2 and collide y axis if |y2-y1|<=(h1+h2)/2
        if (dx<0 && dy<0) return 1;// Collision Left-Bottom for hit1
        else if (dx<0 && dy>0) return 2;// Collision Left-Up for hit1
        else if (dx>0 && dy>0) return 3;// Collision Right-Up for hit1
        else if (dx>0 && dy<0) return 4;// Collision Right-Bottom for hit1
    }
    return 0;
}

int collision_left(Hitbox * hit_mobil, Hitbox * hit_fixed){
 int cond1 = 0;
 int cond2 = 0;
 // Horizontal verification (x)
 if(hit_mobil->point->x + hit_mobil->width > hit_fixed->point->x - COLLISION_TOLERANCE &&
  hit_mobil->point->x + hit_mobil->width <= hit_fixed->point->x) {
  cond1 = 1;
 }
 // Vertical verification (y)
 if(hit_mobil->point->y < hit_fixed->point->y + hit_fixed->height &&
     hit_mobil->point->y + hit_mobil->height > hit_fixed->point->y) {
  cond2 = 1;
   }
 return cond1 && cond2;
}

int collision_top(Hitbox * hit_mobil, Hitbox * hit_fixed) {
 int cond1 = 0;
 int cond2 = 0;

 // Horizontal verification (x)
 if (hit_mobil->point->x + hit_mobil->width > hit_fixed->point->x &&
     hit_mobil->point->x < hit_fixed->point->x + hit_fixed->width) {
  cond1 = 1;
     }
 // Vertical verification (y)
 if (hit_mobil->point->y + hit_mobil->height > hit_fixed->point->y - COLLISION_TOLERANCE &&
     hit_mobil->point->y + hit_mobil->height <= hit_fixed->point->y) {
  cond2 = 1;
     }
 return cond1 && cond2;
}

int collision_right(Hitbox * hit_mobil, Hitbox * hit_fixed){
 int cond1 = 0;
 int cond2 = 0;
 // Horizontal verification (x)
 if(hit_mobil->point->x >= hit_fixed->point->x + hit_fixed->width &&
  hit_mobil->point->x < hit_fixed->point->x + hit_fixed->width + COLLISION_TOLERANCE) {
  cond1 = 1;
 }
 // Vertical verification (y)
 if(hit_mobil->point->y + hit_mobil->height > hit_fixed->point->y &&
   hit_mobil->point->y < hit_fixed->point->y + hit_fixed->height) {
  cond2 = 1;
   }
 return cond1 && cond2;
}

int collision_bottom(Hitbox * hit_mobil, Hitbox * hit_fixed) {
 int cond1 = 0;
 int cond2 = 0;
 if(hit_mobil->point->x + hit_mobil->width > hit_fixed->point->x &&
  hit_mobil->point->x < hit_fixed->point->x + hit_fixed->width) {
  cond1 = 1;
  }
 if(hit_mobil->point->y >= hit_fixed->point->y + hit_fixed->height &&
  hit_mobil->point->y < hit_fixed->point->y + hit_fixed->height + COLLISION_TOLERANCE) {
  cond2 = 1;
 }
 return cond1 && cond2;
}

int collision(Hitbox * hit_mobil, Hitbox * hit_fixed) {
 if(hit_mobil == NULL || hit_fixed == NULL) {
  printf("collision - at least one of hitbox is null\n");
  return INT_MAX;
 }
 return(collision_left(hit_mobil, hit_fixed) || collision_top(hit_mobil, hit_fixed) ||
  collision_right(hit_mobil, hit_fixed) || collision_bottom(hit_mobil, hit_fixed));
}
*/

int collision(Hitbox* h1, Hitbox* h2) {
 if (h1 == NULL || h2 == NULL) {
  printf("collision - at least one hitbox is null\n");
  return -1;
 }

 if (h2->point->x > h1->point->x + h1->width     // h2 est strictement à droite
  || h2->point->x + h2->width < h1->point->x     // h2 est strictement à gauche
  || h2->point->y > h1->point->y + h1->height    // h2 est strictement en dessous
  || h2->point->y + h2->height < h1->point->y)   // h2 est strictement au-dessus
 {
  return 0; // Pas de collision
 }
 return 1; // Collision détectée, même si c’est juste un contact bord à bor
}

/**
 * @brief
 * Directions left, right, .. are given In referencde of hit1.
 * Returns an array of 4 chars coded on 4 bits (0 if no collision, 1 is collison):
 *    (    a     b     c     d      )_2
 *        2^3   2^2   2^1   2^0
 *    2^0 is top ; 2^1 is right ; 2^2 is bottom ; 2^3 is left
 * Powers of 2:
 *    ***0***
 *    3     1
 *    ***2***
 * Exemples:
 *    0000 means no collision
 *    0100 means collison on the bottom
 *    0110 means collison on the right-bottom
 * The returned code is :
 *    0: no collision
 *    1: collision_top
 *    2: collision_right
 *    3:
 *    4: collision_bottom
 *    5:
 *    6:
 *    7:
 *    8: collision_left
 *    9:
 *    10:
 *    11:
 *    12:
 *    13:
 * The flags defines in the header (COLLIDE_TOP, COLLIDE_RIGHT, COLLIDE_BOTTOM, COLLIDE_LEFT)
 * can be chained using the or operator | to check for the desired output.
 */
#define MARGIN 1  // marge en pixels pour éviter les collisions imprécises

uint8_t find_collision2(Hitbox* hit1, Hitbox* hit2) {
 if (hit1 == NULL || hit2 == NULL) {
  return 0;
 }

 uint8_t answ = 0;

 // Calcul des centres
 Point center1 = {hit1->point->x + hit1->width / 2, hit1->point->y + hit1->height / 2};
 Point center2 = {hit2->point->x + hit2->width / 2, hit2->point->y + hit2->height / 2};
 float dx = center2.x - center1.x;
 float dy = center2.y - center1.y;
 float dx_min = fabs(hit2->width + hit1->width) / 2;
 float dy_min = fabs(hit2->height + hit1->height) / 2;

 if (fabs(dx) <= dx_min && fabs(dy) <= dy_min) {
  float delta_x_left = (hit1->point->x) - (hit2->point->x + hit2->width);
  float delta_x_right = (hit1->point->x + hit1->width) - (hit2->point->x);

  if (delta_x_left >= 0 && collision(hit1, hit2)) answ |= 1 << 3; // Collision Left
  if (delta_x_right <= 0 && collision(hit1, hit2)) answ |= 1 << 1; // Collision Right

  float delta_y_top = (hit1->point->y) - (hit2->point->y + hit2->height);
  float delta_y_bottom = (hit1->point->y + hit1->height) - (hit2->point->y);

  if (delta_y_bottom <= 0 && collision(hit1, hit2)) answ |= 1 << 2; // Collision Bottom
  if (delta_y_top >= 0 && collision(hit1, hit2)) answ |= 1 << 0; // Collision Top
 }

 return answ;
}


/**
 * @brief
 * Directions left, right, .. are given In referencde of hit1.
 * Returns an array of 4 chars coded on 4 bits (0 if no collision, 1 is collison):
 *    (    a     b     c     d      )_2
 *        2^3   2^2   2^1   2^0
 *    2^0 is top ; 2^1 is right ; 2^2 is bottom ; 2^3 is left
 * Powers of 2:
 *    ***0***
 *    3     1
 *    ***2***
 * Exemples:
 *    0000 means no collision
 *    0100 means collison on the bottom
 *    0110 means collison on the right-bottom
 * The returned code is :
 *    0: no collision
 *    1: collision_top
 *    2: collision_right
 *    3:
 *    4: collision_bottom
 *    5:
 *    6:
 *    7:
 *    8: collision_left
 *    9:
 *    10:
 *    11:
 *    12:
 *    13:
 * The flags defines in the header (COLLIDE_TOP, COLLIDE_RIGHT, COLLIDE_BOTTOM, COLLIDE_LEFT)
 * can be chained using the or operator | to check for the desired output.
 */
uint8_t find_collision(Hitbox* hit1, Hitbox* hit2) {
    // Security
    if (hit1==NULL || hit2==NULL){
        return 0;
    }

    uint8_t answ=0;

    // Weird calculations because not centered
    Point center1={hit1->point->x+hit1->width/2, hit1->point->y+hit1->height/2};
    //printf("\n#########P1: x %f y %f\n", center1.x, center1.y);
    Point center2={hit2->point->x+hit2->width/2, hit2->point->y+hit2->height/2};
    //printf("\n#########P2: x %f y %f\n", center2.x, center2.y);
    float dx=center2.x-center1.x;
    printf("dx: %f\n", dx);
    float dy=center2.y-center1.y;
    printf("dy: %f\n", dy);
    float dx_min=fabs(hit2->width+hit1->width)/2;
    float dy_min=fabs(hit2->height+hit1->height)/2;

    //printf("\n#########Out\n");
    // Collision if collide x axis if |x2-x1|<=(w1+w2)/2 and collide y axis if |y2-y1|<=(h1+h2)/2
    if (fabs(dx)<=dx_min && fabs(dy)<=dy_min){
        //printf("\n#########In: dx: %f dy: %f\n", dx, dy);

        float delta_x_left=(hit1->point->x)-(hit2->point->x);
        float delta_x_right=(hit1->point->x+hit1->width)-(hit2->point->x+hit2->width);

        if (delta_x_left>=0) answ|= 1<<3;// Collision Left for hit1
        if (delta_x_right<=0) answ|= 1<<1;// Collision Right for hit1

        float delta_y_top=(hit1->point->y)-(hit2->point->y);
        float delta_y_bottom=(hit1->point->y+hit1->height)-(hit2->point->y+hit2->height);

        if (delta_y_bottom<=0) answ|= 1<<2;// Collision Bottom for hit1
        if (delta_y_top>=0) answ|= 1<<0;// Collision Top for hit1
    }

    return answ;
}


uint8_t find_collision3(Hitbox* hit1, Hitbox* hit2) {
    if (!hit1 || !hit2) return 0;

    // Centre des hitbox (en supposant que point.x, point.y est en haut-gauche)
    float x1 = hit1->point->x + hit1->width / 2.0f;
    float y1 = hit1->point->y + hit1->height / 2.0f;
    float x2 = hit2->point->x + hit2->width / 2.0f;
    float y2 = hit2->point->y + hit2->height / 2.0f;

    float dx = x1 - x2;
    float dy = y1 - y2;

    float w = (hit1->width + hit2->width) / 2.0f;
    float h = (hit1->height + hit2->height) / 2.0f;

    uint8_t result = 0;

    if (fabs(dx) <= w && fabs(dy) <= h) {

        // Collision confirmée

        if( ((hit2->point->y+hit2->height)>= (hit1->point->y+0.01)) &&
        ((hit2->point->y)<=(hit1->point->y+hit1->height-0.01)) ) { // collision on left or right
            if( dx < 0) {
                result |= 1 << 3; // Collision Right
                hit1->point->x = hit2->point->x -  (hit1->width) -0.01; // Move hit1 to the left of hit2
            } else {
                result |= 1 << 1; // Collision Left
                hit1->point->x = hit2->point->x + (hit2->width) +0.01; // Move hit1 to the right of hit2
            }

        }else if(((hit2->point->x+(hit2->width))>= (hit1->point->x+0.01)) && 
        ((hit2->point->x)<= (hit1->point->x+hit1->width-0.01)) ) { // collision on top or bottom
            if( dy < 0) {
                result |= 1 << 2; // Collision Bottom
                hit1->point->y = hit2->point->y - (hit1->height) -0.01; // Move hit1 above hit2
            } else {
                result |= 1 << 0; // Collision Top
                hit1->point->y = hit2->point->y + (hit2->height) +0.01; // Move hit1 below hit2
            }
        }
        
    }

    return result;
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
 float p3_Y = hit->point->y + hit->height;
 //Bas gauche
 float p4_X = hit->point->x;
 float p4_Y = hit->point->y + hit->height;

 //Affichage de la hitbox
 printf("Hitbox :\n");
 printf("\tPoint 1 : (%0.2f, %0.2f)\n", p1_X, p1_Y);
 printf("\tPoint 2 : (%0.2f, %0.2f)\n", p2_X, p2_Y);
 printf("\tPoint 3 : (%0.2f, %0.2f)\n", p3_X, p3_Y);
 printf("\tPoint 4 : (%0.2f, %0.2f)\n", p4_X, p4_Y);
}


void draw_hitbox(sfRenderWindow* window, Hitbox* hb, sfColor color, float scale) {
    sfRectangleShape* rect = sfRectangleShape_create();
    sfVector2f pos = {hb->point->x * scale, hb->point->y * scale};
    sfVector2f size = {hb->width * scale, hb->height * scale};

    sfRectangleShape_setPosition(rect, pos);
    sfRectangleShape_setSize(rect, size);
    sfRectangleShape_setFillColor(rect, color);
    sfRenderWindow_drawRectangleShape(window, rect, NULL);
    sfRectangleShape_destroy(rect);
}


/*
// MAIN

#define STEP 0.1f

int main() {
    Point* p1 = init_point(0.0, 5.0);
    Point* p2 = init_point(1.0, 1.0);
    Point* p3 = init_point(0.0, 0.0);
    Point* p4 = init_point(0.0, 1.0);
    Point* p5 = init_point(4.0, 1.0);

    Hitbox* h1 = init_hitbox(p1, 5.0, 1.0);
    Hitbox* h2 = init_hitbox(p2, 1.0, 1.0);
    Hitbox* h3 = init_hitbox(p3, 5.0, 1.0);
    Hitbox* h4 = init_hitbox(p4, 1.0, 3.0);
    Hitbox* h5 = init_hitbox(p5, 1.0, 3.0);

    sfVideoMode mode = {800, 600, 32};
    sfRenderWindow* window = sfRenderWindow_create(mode, "Hitbox Viewer", sfResize | sfClose, NULL);

    float scale = 100.0f; // facteur de zoom pour affichage

    while (sfRenderWindow_isOpen(window)) {
        sfEvent event;
        while (sfRenderWindow_pollEvent(window, &event)) {
            if (event.type == sfEvtClosed) {
                sfRenderWindow_close(window);
            }

            // Déplacement clavier à l'appui (appui unique)
            if (event.type == sfEvtKeyPressed) {
                switch (event.key.code) {
                    case sfKeyW:
                    case sfKeyZ:  // pour clavier AZERTY
                        h2->point->y -= STEP;
                        break;
                    case sfKeyS:
                        h2->point->y += STEP;
                        break;
                    case sfKeyA:
                    case sfKeyQ:  // pour clavier AZERTY
                        h2->point->x -= STEP;
                        break;
                    case sfKeyD:
                        h2->point->x += STEP;
                        break;
                    default:
                        break;
                }
            }
        }

        // Recalcul des collisions
        uint8_t mask = 0;
        mask |= find_collision(h2, h1);
        mask |= find_collision(h2, h3);
        mask |= find_collision(h2, h4);
        mask |= find_collision(h2, h5);

        // Affichage console (optionnel)
        printf("mask : %u | pos: (%.2f, %.2f)\n", mask, h2->point->x, h2->point->y);

        // Affichage graphique
        sfRenderWindow_clear(window, sfBlack);

        // Axe horizontal
        sfRectangleShape* axis = sfRectangleShape_create();
        sfVector2f axis_pos = {0, 0};
        sfVector2f axis_size = {800, 2};
        sfRectangleShape_setPosition(axis, axis_pos);
        sfRectangleShape_setSize(axis, axis_size);
        sfRectangleShape_setFillColor(axis, sfWhite);
        sfRenderWindow_drawRectangleShape(window, axis, NULL);
        sfRectangleShape_destroy(axis);

        // Dessin des hitbox
        draw_hitbox(window, h1, sfBlue, scale);
        draw_hitbox(window, h2, mask != 0 ? sfRed : sfGreen, scale);
        draw_hitbox(window, h3, sfBlue, scale);
        draw_hitbox(window, h4, sfBlue, scale);
        draw_hitbox(window, h5, sfBlue, scale);

        sfRenderWindow_display(window);
    }

    // Libération mémoire
    free(p1); free(p2); free(p3);
    free(h1); free(h2); free(h3);
    sfRenderWindow_destroy(window);

    return 0;
}
*/
