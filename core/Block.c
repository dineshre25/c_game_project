//
// Created by Friday on 2/6/25.
//
#include <stdio.h>
#include <stdlib.h>
#include "Block.h"



Block * init_block(Block_type bt){
  Block *b= (Block*) malloc(sizeof(Block));
  if (b==NULL){
    printf("%s","Memory allocation failled");
    return NULL;
  }
  b->blocktype = bt;
  b->anim=NULL;
  b->p=NULL;
}

void set_point_block(Block *b,Point *p){
  b->p=p;
}

void set_animation_block(Block *b, Animaiton *a){
  b->anim=a;
}

void set_blocktype(Block * b, Block_type bt){
  b->blocktype =bt;
}

char * get_image_path(Block *b){
  if(b->blocktype != NULL){
    return image_path[(int)(b->blocktype)];
  }
  return NULL ;
}

Hitbox * generate_hitbox(Block *b){
  Hitbox *h= init_square_hitbox(b->p,BLOCK_SIZE);
  return h;
}




