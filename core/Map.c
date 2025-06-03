
//
// Created by Friday on 2/4/25.
//

#include "Map.h"
#include "../view/display.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "Coin.h"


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
  m->start = NULL;
  m->finish = NULL;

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
                if(m->blocks[i][j]->blocktype==Start) {
                   m->start = m->blocks[i][j];
                }
                if(m->blocks[i][j]->blocktype==Finish) {
                   m->finish = m->blocks[i][j];
                }
            }
        }
    }
    int nb_coin = NB_COIN;
    Position_coin* pposition = spawn_coins(m, &nb_coin);

    for (int i = 0; i < nb_coin; i++) {
        int x = pposition[i].i;
        int y = pposition[i].j;

        // Par sécurité
        if (m->blocks[x][y] == NULL) {
            m->blocks[x][y] = generate_block(Gold, x, y);
            generate_texture(m, m->blocks[x][y]);
            m->blocks[x][y]->sprite = sfSprite_create();
            sfSprite_setTexture(m->blocks[x][y]->sprite,
                                m->textures[(int)m->blocks[x][y]->blocktype], sfTrue);
            m->nb_blocks++;
        }
    }
    free(pposition);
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
Block** get_neighbours(Map* m, Hitbox* hit, int* nb_neighbours) {
  if (hit == NULL || m == NULL || nb_neighbours == NULL) {
      printf("get_blocks_in_hitbox - at least one parameter is null\n");
      return NULL;
  }

  int i1 = hit->point->x / BLOCK_SIZE;
  int j1 = hit->point->y / BLOCK_SIZE;
  int i2 = (hit->point->x + hit->width - BLOCK_SIZE) / BLOCK_SIZE;
  int j2 = (hit->point->y + hit->height - BLOCK_SIZE) / BLOCK_SIZE;

  int nb_cols = m->width / BLOCK_SIZE;
  int nb_rows = m->height / BLOCK_SIZE;

  if (i1 < 0) i1 = 0;
  if (j1 < 0) j1 = 0;
  if (i2 >= nb_cols) i2 = nb_cols - 1;
  if (j2 >= nb_rows) j2 = nb_rows - 1;

    printf("$$$$$$$$$$$$$ i1= %d, i2= %d\n", i1, i2);

  int malloc_size = (i2 - i1 + 1) * (j2 - j1 + 1);
  Block** neighbors = malloc(malloc_size * sizeof(Block*));

  int count = 0;
  for (int j = j1; j <= j2; j++) {
      for (int i = i1; i <= i2; i++) {
          if(m->blocks[j][i] != NULL && m->blocks[j][i]->h != NULL) {
              neighbors[count++] = m->blocks[j][i]; // [j][i] = [y][x]
          }
      }
  }

  *nb_neighbours = count;
    printf("$$$$$$$$$$$$$$$$$$$$$$$$%d\n", count);
  return neighbors;
}

/**
 * @brief
 * Parcours tt la map pour trouver les collisons avec la uint8_t get_collisions(Map* m, Hitbox* hit)
 * TODO: use the get_neibours func
 */
uint8_t get_collisions(Map* pmap, Hitbox* phitbox) {
    uint8_t register_=0;// Contains all the collisions with the neighbouring blocks
    for (int j=0 ; j < (pmap->width/BLOCK_SIZE); j++){
        for (int k=0; k < (pmap->height/BLOCK_SIZE) ; k++){
            if (pmap->blocks[j][k] != NULL && pmap->blocks[j][k]->h != NULL && pmap->blocks[j][k]->blocktype != Gold) {
                register_ |= find_collision(phitbox, pmap->blocks[j][k]->h, NULL);
            }
        }
    }
    return register_;
}

uint8_t get_neighbours_collisions(Map* pmap, Hitbox* phitbox) {
    uint8_t register_ = 0;
    int nb_neighbours = 0;
    Block** pblock = get_neighbours(pmap, phitbox, &nb_neighbours);
    for(int i = 0; i < nb_neighbours; i++) {
        register_ |= find_collision(phitbox, pblock[i]->h, NULL);
    }
    free(pblock);
    return register_;
}



