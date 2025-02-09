//
// Created by Friday on 2/6/25.
//

#ifndef BLOCK_H
#define BLOCK_H

#include "Point.h"
#include "Animation.h"
#include "Game_info.h"
#include "Hitbox.h"

#define BLOCK_SIZE 4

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



#endif //BLOCK_H
