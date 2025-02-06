//
// Created by Friday on 2/4/25.
//

#ifndef MAP_H
#define MAP_H


#define BLOCK_SIZE 5

typedef enum {Void,Stone,Quarts,Sand,Water,Lava,tree} Block; //each block - 5dm=0.5m


typedef struct {
  Block **blocks;
  char *background_image;
  int width; //en dm
  int length; //en dm
}Map;






#endif //MAP_H
