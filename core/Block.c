//
// Created by Friday on 2/6/25.
//
#include <stdio.h>
#include <stdlib.h>
#include "Block.h"


/**
 * @brief
 * Creates a new block
 * @param[in] : /block type  : bt
 * @return : /Adress of the block : Block
 */
Block * init_block(Block_type bt){
  Block *b= (Block*) malloc(sizeof(Block));
  if (b==NULL){
    printf("%s","Memory allocation failled");
    return NULL;
  }
  b->blocktype = bt;
  b->anim=NULL;
  b->p=NULL;
  b->h=NULL;
  return b;
}


/**
 * @brief
 * Modifies or sets the coordinates of the block
 * @param[in] : /block to be modified: Block *b, Point *p
 */
void set_point_block(Block *b,Point *p){
  b->p=p;
}

/**
 * @brief
 * Modifies or sets the animation for the block
 * @param[in] : /block to be animated : Block *b, Point *p
 */
void set_animation_block(Block *b, Animation *a){
  b->anim=a;
}

/**
 * @brief
 * Gives the path of the image corresponding to the block
 * @param[in] : Block *b
 * @return : the path
 */
char * get_image_path(Block *b){
  if(b->blocktype != NULL){
    return image_path[(int)(b->blocktype)];
  }
  return NULL ;
}

/**
 * @brief
 * Generates a hitbox for the block if its coordinates exist
 * @param[in] : Block *b
 */
void generate_hitbox(Block *b){
  if(b->p!=NULL) b->h = init_square_hitbox(b->p,BLOCK_SIZE);
}

void generate_point_from_matrix(Block *b, int i, int j){
  float x =(float)((0.5 + i)*BLOCK_SIZE);
  float y =(float)((0.5 + j)*BLOCK_SIZE);
  b->p= init_point(x,y);
}



Block generate_block(Block_type bt, int i, int j){
  Block *b=init_block(bt);
  generate_point_from_matrix(b,i,j);
  generate_hitbox(b);
  //generate_animation(b);
  return *b;
}


void free_block(Block *b){
  if(b==NULL) return;
  if(b->p!=NULL) free_point(b->p);
  //if(b->anim!=NULL) free_animation(b->anim);
  if(b->h!=NULL) free_hitbox(b->h);
  free(b);
}







