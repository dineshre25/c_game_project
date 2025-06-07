#include "Block.h"


/**
 * @brief
 * Creates a new block
 * @param[in] : /block type  : bt
 * @return : /Address of the block : Block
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
  b->sprite=NULL;
  b->texture=NULL;
  return b;

}

/**
 * @brief
 * Gets the block_type of the block
 * @param[in] : /block
 */
int get_block_type(Block *b) {
  return (int)b->blocktype;
}

/**
 * @brief
 * Gives the path of the image corresponding to the block
 * @param[in] : Block *b
 * @return : the path
 */
const char* get_image_path(Block *b){
  return image_path[(int)(b->blocktype)];
}


/**
 * @brief
 * Modifies or sets the animation for the block
 * @param[in] : /block to be animated : Block *b, Point *p
 */
static void generate_animation(Block *b){
  b->anim=NULL;
}



/**
 * @brief
 * Generates a hitbox for the block if its coordinates exist
 * @param[in] : Block *b
 */
static void generate_hitbox(Block *b){
  if(b->blocktype== Start) {
    b->h=NULL;
    return;
  }else if(b->blocktype==Finish) {
    b->h = init_hitbox(b->p,BLOCK_SIZE*2,BLOCK_SIZE*3);
  }else{
    b->h = init_hitbox(b->p,BLOCK_SIZE,BLOCK_SIZE);
  }
 
}

static void generate_point_from_matrix(Block *b, const int i, const int j){
  float x =(float)(i*BLOCK_SIZE);
  float y =(float)(j*BLOCK_SIZE);
  b->p=init_point(x,y);
}



Block * generate_block(const Block_type bt, const int i, const int j){
  if (bt==0) return NULL;
  Block *b=init_block(bt);
  generate_point_from_matrix(b,i,j);
  generate_hitbox(b);
  generate_animation(b);
  b->sprite = sfSprite_create();
  b->texture = sfTexture_createFromFile(get_image_path(b), NULL);
  
  sfSprite_setTexture(b->sprite, b->texture, sfTrue);
  return b;
}


void free_block(Block *b){
  if(b==NULL) return;
  if(b->h!=NULL) free_hitbox(b->h);
  if(b->texture!=NULL)destroy_Texture(sfSprite_getTexture(b->sprite));
  if(b->sprite!=NULL) sfSprite_destroy(b->sprite);
  //if(b->anim!=NULL) free_animation(b->anim);
  if(b->p!=NULL){
    free_point(b->p);
  }
  free(b);
}







