//
// Created by parallels on 3/10/25.
//

#include <string.h>
#include <stdio.h>
#include "Collision.h"


Collision * init_collision() {
    Collision * col = (Collision *)malloc(sizeof(Collision));
    if(col == NULL) {
        fprintf(stderr, "new_collision - malloc failure\n");
        return NULL;
    }
    col->left = 0;
    col->top = 0;
    col->right = 0;
    col->bottom = 0;
    return col;
}

int collision(Hitbox * hit1, Hitbox * hit2){        //todo

  return 0;
}

int collision_character(Character * character, Level * plevel) {
    if (!character || !plevel || !plevel->pmap) {
        printf("collision_character - at least one of the parameter is null\n");
        return -1;
    }

    int left_tile = character->pcoords->x / BLOCK_SIZE;
    int top_tile = character->pcoords->y / BLOCK_SIZE;
    int right_tile = (character->pcoords->x + character->phit_box->width - 1) / BLOCK_SIZE;
    int bottom_tile = (character->pcoords->y + character->phit_box->height - 1) / BLOCK_SIZE;

    int map_width = plevel->pmap->width;
    int map_height = plevel->pmap->height;

    if (left_tile < 0) left_tile = 0;
    if (right_tile >= map_width) right_tile = map_width - 1;
    if (top_tile < 0) top_tile = 0;
    if (bottom_tile >= map_height) bottom_tile = map_height - 1;


    int i;
    for (i = left_tile; i <= right_tile; i++) {
        if (plevel->pmap->map_matrix[i][top_tile] != 0) {
            character->pcollision->top = 1;
        }
        if (plevel->pmap->map_matrix[i][bottom_tile] != 0) {
            character->pcollision->bottom = 1;
        }
    }
    for (i = top_tile; i <= bottom_tile; i++) {
        if (plevel->pmap->map_matrix[left_tile][i] != 0) {
            character->pcollision->left = 1;
        }
        if (plevel->pmap->map_matrix[right_tile][i] != 0) {
            character->pcollision->right = 1;
        }
    }
    return (character->pcollision->left + character->pcollision->right +
            character->pcollision->top + character->pcollision->bottom);
}
