//
// Created by Friday on 2/4/25.
//

#ifndef MAP_H
#define MAP_H

#include <stdio.h>
#include <stdlib.h>
#include <stdin.h>
#include "Point.h"
#include "Block.h"

#define BLOCK_SIZE 5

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
  int width; //in block unity  ??
  int length; //in block unity ??
  Block ** blocks;
}Map;


Map* init_map(int l, int w, char *image);




#endif //MAP_H
