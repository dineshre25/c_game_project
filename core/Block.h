//
// Created by Friday on 2/6/25.
//

#ifndef BLOCK_H
#define BLOCK_H

#include <stdio.h>
#include <stdlib.h>

#include "debug.h"
#include "Game_info.h"
#include "Point.h"
#include "Animation.h"
#include "Hitbox.h"
#include <SFML/Graphics.h>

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
  sfSprite *sprite;
  sfTexture *texture; // Texture for the sprite
}Block;

Block * init_block(Block_type bt);

const char * get_image_path(Block *b);

int get_block_type(Block *b);

Block * generate_block(Block_type bt, int i, int j);

void free_block(Block *b);


//for test purpose :







#endif //BLOCK_H
