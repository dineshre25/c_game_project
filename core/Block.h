//
// Created by Friday on 2/6/25.
//

#ifndef BLOCK_H
#define BLOCK_H

#include "Point.h"
#include "Animation.h"
#include "Game_info.h"
#include "Hitbox.h"
#include <stdio.h>
#include <stdlib.h>



/**
* struct Block
* @brief:
* Used to descibe a block
* intergrated in a map
* it can be animated of not, depends on if the Animation pointer in NULL or not
*/
typedef struct{
  Block_type blocktype;
  Point *p;
  Animation * anim;
  Hitbox *h;
}Block;

Block * init_block(Block_type bt);
void set_point_block(Block *b,Point *p);
void set_animation_block(Block *b, Animaiton *a);
char * get_image_path(Block *b);
void generate_hitbox(Block *b);
void generate_point_from_matrix(Block *b, int i, int j);
Block generate_block(Block_type bt, int i, int j);
void free_block(Block *b);


#endif //BLOCK_H
