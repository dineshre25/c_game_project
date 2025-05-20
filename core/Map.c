
//
// Created by Friday on 2/4/25.
//

#include "Map.h"
#include "../view/display.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>






/**
 * @brief
 * Creates a new map with default characteristics
 * @param[in] : none
 * @return : Pointer to a new Map
 */
Map* init_map_default(){
    Map* m=(Map*)malloc(sizeof(Map));

    if(m==NULL){
        printf("%s","Problème d'allocation de la map");
        return NULL;
    }

    m->height = 10;
    m->width = 10;
    m->nb_blocks = 0;

    m->background_image = (char *) malloc(sizeof(char)*SIZEMAX);
    strcpy(m->background_image, MapPaths[0]);

    int math=40/BLOCK_SIZE;
    int matw=40/BLOCK_SIZE;

    m->blocks=(Block ***)(malloc(sizeof(Block*)*matw));
    if(m->blocks==NULL){
        printf("%s","Problème d'allocation des blocs");
        return NULL;
    }
    int i,j;
    for (i=0 ; i<matw ; i++){
        m->blocks[i]=(Block**)(calloc(sizeof(Block*), math));
       // m->blocks[i]=(Block**)(malloc(sizeof(Block*)*math));
        //for(j=0 ; j<math ; j++){
        //    m->blocks[i][j]=NULL;
        //}
    }
    m->textures = (sfTexture**)calloc(sizeof(sfTexture*), BLOCK_TYPE_SIZE);
    if(m->textures == NULL){
        printf("%s","Problème d'allocation des textures");
        return NULL;
    }

    //for (i=0 ; i<BLOCK_TYPE_SIZE ; i++) {
    //    m->textures[i]=NULL;
    //}

    return m;
}

/**
 * @brief
 * Creates a new map
 * @param[in] : /width, height and image path for background
 * @return : /Address of the Map : Map
 */
Map* init_map(const int w, const int h, const char * image){
  Map *m=(Map*)malloc(sizeof(Map));

  if(m==NULL){
      printf("%s","Problème d'allocation de la map");
      return NULL;
  }

  m->height = h;
  m->width =w;
  m->nb_blocks=0;   

  m->background_image = (char *) malloc(sizeof(char)*SIZEMAX);
  if(image!=NULL) strcpy(m->background_image, image);
  else{
    return NULL;
  }

  int math=h/BLOCK_SIZE;
  int matw=w/BLOCK_SIZE;

  m->blocks=(Block ***)(malloc(sizeof(Block*)*matw));
  int i,j;
  for (i=0;i<matw;i++){
      m->blocks[i]=(Block**)(malloc(sizeof(Block*)*math));
      for(j=0;j<math;j++){
          m->blocks[i][j]=NULL;
      }
  }
  m->textures =(sfTexture**)malloc(BLOCK_TYPE_SIZE*sizeof(sfTexture*));
  for (i=0;i<BLOCK_TYPE_SIZE;i++) {
      m->textures[i]=NULL;
  }
  return m;
}


/**
 * @brief
 * Sets the image path of background image
 * @param[in] : /Map and image path
 */
void set_map_image(Map *m,const char *image){
    strcpy(m->background_image, image);
}

/**
 * @brief
 * Generates a new texture for the block/sprite
 * @param[in] : /block type, x and y coordinates
 * @return : /Address of the Block : Block
 */
static void generate_texture(Map *m,Block *b) {
    int x=(int)b->blocktype;
    m->textures[x] = sfTexture_createFromFile(get_image_path(b),NULL);
    if (m->textures[x]!=NULL ) {

    }
}




/**
 * @brief
 * Updates the sprites coordinates and scale of the map
 * @param[in] : /Map to be updated
 */
void update_sprites(Map *m, Point *pview_center, float scale) {
    int i,j;
    for(i=0; i<m->width/BLOCK_SIZE; i++){
        for(j=0; j<m->height/BLOCK_SIZE; j++){
            if (m->blocks[i][j]!=NULL) {
                sfVector2f position = {((m->blocks[i][j]->p->x)-(pview_center->x))*(scale),
                                      ((m->blocks[i][j]->p->y)-(pview_center->y))*(scale)};
                sfSprite_setPosition(m->blocks[i][j]->sprite,position);
                float sprite_scale=(BLOCK_SIZE*scale)/((float)32);
                sfVector2f scale={sprite_scale,sprite_scale};
                sfSprite_setScale(m->blocks[i][j]->sprite, scale);
            }
        }
    }
}








/**
 * @brief
 * Creates a new map from a csv file
 * @param[in] : /Window and map file path
 * @return : /Address of the Map : Map
 */
Map* load_map(const char * filename){

    FILE *f=fopen(filename,"r");

    if(f==NULL){
        printf("Map could not be opened\n");
        return NULL;
    }

    int w,h;
    char image[SIZEMAX];
    fscanf(f,"%d",&w);
    fscanf(f,"%d",&h);
    fscanf(f,"%s",image);

    printf("done map\n");

    Map *m= init_map(w,h,image);

    if(m==NULL){
        printf("Map could not be created\n");
        fclose(f);
        return NULL;
    }

    int x=w/BLOCK_SIZE;
    int y=h/BLOCK_SIZE;
    int i,j;
    m->nb_blocks=0;

    for(j=0; j<y; j++){
        for(i=0; i<x; i++){
            int temp;
            fscanf(f,"%d",&temp);
            if (temp!=0) {
                m->blocks[i][j]=generate_block(temp,i,j);
                m->nb_blocks++;
                generate_texture(m, m->blocks[i][j]);
                m->blocks[i][j]->sprite = sfSprite_create();
                sfSprite_setTexture(m->blocks[i][j]->sprite, m->textures[(int)(m->blocks[i][j]->blocktype)], sfTrue);
            }
        }
    }
    fclose(f);
    

    return m;
}


/**
 * @brief
 * Prints the created map for test purpose
 * @param[in] : /Map loaded from map file
 */
void print_map(Map *m){
  if (m == NULL) return;

  int i,j;
  printf("%s\n",m->background_image);
  for(j=0; j<(m->height/BLOCK_SIZE); j++){
    for(i=0; i<(m->width/BLOCK_SIZE); i++){
      if(m->blocks[i][j]==NULL){
        printf(" ");
      }
      else{
      	printf("%d",m->blocks[i][j]->blocktype);
      }
    }
    printf("\n");
  }
}

/**
 * @brief
 * frees the map
 * @param[in] : /Map to be freed
 */
void free_map(Map *m){
  if(m==NULL) return;
  int x=m->width/BLOCK_SIZE;
  int y=m->height/BLOCK_SIZE;
  int i,j;
  for(i=0; i<x; i++){
    for(j=0; j<y; j++){
      free_block(m->blocks[i][j]);
    }
  }
  for(i=0; i<x; i++){
    free(m->blocks[i]);
  }
  free(m->blocks);
  free(m->background_image);
  destroy_TabTexture(m->textures, BLOCK_TYPE_SIZE);
  free(m);
}


/**
 * @brief
 * get the list of the neighbours blocks
 * @param m map
 * @param hit hitbox
 * @param nb_neighbours number of neighbour blocks
 * @return list 1D of neighbours blocks
 */
Block** get_blocks_in_hitbox(Map* m, Hitbox* hit, int* nb_blocks) {
    if (!hit || !m || !nb_blocks) {
        fprintf(stderr, "get_blocks_in_hitbox - NULL parameter\n");
        return NULL;
    }

    int i1 = hit->point->x / BLOCK_SIZE;
    int j1 = hit->point->y / BLOCK_SIZE;
    int i2 = (hit->point->x + hit->width  - 1) / BLOCK_SIZE;
    int j2 = (hit->point->y + hit->height - 1) / BLOCK_SIZE;

    int nb_cols = m->width / BLOCK_SIZE;
    int nb_rows = m->height / BLOCK_SIZE;

    i1 = (i1 < 0) ? 0 : i1;
    j1 = (j1 < 0) ? 0 : j1;
    i2 = (i2 >= nb_cols) ? nb_cols - 1 : i2;
    j2 = (j2 >= nb_rows) ? nb_rows - 1 : j2;

    int malloc_size = (i2 - i1 + 1) * (j2 - j1 + 1);
    Block** blocks = malloc(malloc_size * sizeof(Block*));
    if (!blocks) {
        perror("malloc failed in get_blocks_in_hitbox");
        *nb_blocks = 0;
        return NULL;
    }

    int count = 0;
    for (int j = j1; j <= j2; j++) {
        for (int i = i1; i <= i2; i++) {
            Block* b = m->blocks[j][i];
            if (b != NULL) {
                blocks[count++] = b;
            }
        }
    }

    *nb_blocks = count;
    return blocks;
}




