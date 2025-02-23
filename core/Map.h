//
// Created by Friday on 2/4/25.
//

#ifndef MAP_H
#define MAP_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Point.h"
#include "Block.h"
#include "Game_info.h"


/**
* struct Map
* @brief:
* Used to descibe a block
* intergrated in a map
*it can be animated of not, depends on if the Animation pointer in NULL or not
*/
typedef struct {
  char **map_matrix;
  char *background_image;
  int width; //x
  int height; //y
  Block * blocks;
}Map;


//Map* init_map(int l, int w, char *image);
Map * load_map(char * filename, int *map_size);
void print_map(Map *m);
void free_map(Map *m);



#endif //MAP_H
