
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
    m->nb_sprites = 0;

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
  m->nb_sprites=0;

  m->factor= (sfVector2f){1,1};
  m->scale= (sfVector2f){1,1};
  m->ref= (sfVector2f){0,0};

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

static void generate_texture(Map *m,Block *b) {
    int x=b->blocktype;
    m->textures[x] = sfTexture_createFromFile(get_image_path(b),NULL);

    if (m->textures[x]!=NULL ) {
        ;// TODO
    }
}


/**
 * @brief
 * Sets the pixel scale of the map
 * @param[in] : /Map and window
 */
void set_pixel_scale(Map *m,sfRenderWindow *window){
    sfVector2u size = sfRenderWindow_getSize(window);
    float w_y = size.y;
    float ratio = m->width/(float)m->height;
    float w_x = w_y*ratio;
    float refx=(size.x-w_x)/2;
    float scle=(w_y*BLOCK_SIZE)/(32*(float)m->height);
    //sfVector2f scle = { scale, scale };
    //float w_block_size = (w_y*BLOCK_SIZE)/(float)m->height;
    float factorx = w_x/m->width;
    float factory = w_y/m->height;
    m->factor.x = factorx;
	m->factor.y =factory;
    m->scale.x = scle;
	m->scale.y = scle;
    m->ref.x = refx;
    m->ref.y = 0;
}


/**
 * @brief
 * Updates the sprites coordinates and scale of the map
 * @param[in] : /Map to be updated
 */
void update_sprites(Map *m) {
    int i,j;
    int nb=0;
    for(j=0; j<m->height/BLOCK_SIZE; j++){
        for(i=0; i<m->width/BLOCK_SIZE; i++){
            if (m->blocks[i][j]!=NULL) {
              sfSprite_setScale(m->sprites[nb], m->scale);
              sfVector2f position = {(m->blocks[i][j]->p->x)*(m->factor.x)+(m->ref.x),(m->blocks[i][j]->p->y)*(m->factor.y)+(m->ref.y)};
              sfSprite_setPosition(m->sprites[nb],position);
              nb++;
            }
        }
    }
}

/**
 * @brief
 * Generates the sprites for the map
 * @param[in] : /Map and window
 */
static void generate_sprites(Map *m, sfRenderWindow *window) {
	set_pixel_scale(m,window);
    m->sprites=(sfSprite**)malloc(sizeof(sfSprite*)*m->nb_sprites);
    int i,j;
    int nb=0;
    for(j=0; j<m->height/BLOCK_SIZE; j++){
        for(i=0; i<m->width/BLOCK_SIZE; i++){
            if (m->blocks[i][j]!=NULL) {
              m->sprites[nb] = sfSprite_create();
              sfSprite_setTexture(m->sprites[nb], m->textures[(int)(m->blocks[i][j]->blocktype)], sfTrue);
              sfSprite_setScale(m->sprites[nb], m->scale);
              sfVector2f position = {(m->blocks[i][j]->p->x)*(m->factor.x)+(m->ref.x),(m->blocks[i][j]->p->y)*(m->factor.y)+(m->ref.y)};
              sfSprite_setPosition(m->sprites[nb],position);
              nb++;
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
Map* load_map(const char * filename, sfRenderWindow *window){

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
    m->nb_sprites=0;

    for(j=0; j<y; j++){
        for(i=0; i<x; i++){
            int temp;
            fscanf(f,"%d",&temp);
            if (temp!=0) {
                m->blocks[i][j]=generate_block(temp,i,j);
                m->nb_sprites++;
                generate_texture(m, m->blocks[i][j]);
            }
        }
    }
    fclose(f);
    generate_sprites(m, window);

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
  int x=m->width/BLOCK_SIZE;
  int y=m->height/BLOCK_SIZE;
  int i,j;
  for(j=0; j<y; j++){
    for(i=0; i<x; i++){
      free(m->blocks[i][j]);
    }
  }
  for(i=0; i<x; i++){
    free(m->blocks[i]);
  }
  free(m->blocks);
  free(m->background_image);
  destroy_TabSprite(m->sprites, m->nb_sprites);
  destroy_TabTexture(m->textures, m->nb_sprites);
  //free(m->factor);
  //free(m->scale);
  //free(m->ref);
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
  int i2 = (hit->point->x + hit->width  - 1) / BLOCK_SIZE;
  int j2 = (hit->point->y + hit->height - 1) / BLOCK_SIZE;

  int nb_cols = m->width / BLOCK_SIZE;
  int nb_rows = m->height / BLOCK_SIZE;

  if (i1 < 0) i1 = 0;
  if (j1 < 0) j1 = 0;
  if (i2 >= nb_cols) i2 = nb_cols - 1;
  if (j2 >= nb_rows) j2 = nb_rows - 1;

  int malloc_size = (i2 - i1 + 1) * (j2 - j1 + 1);
  Block** neighbors = malloc(malloc_size * sizeof(Block*));

  int count = 0;
  for (int j = j1; j <= j2; j++) {
      for (int i = i1; i <= i2; i++) {
          neighbors[count++] = m->blocks[j][i]; // [j][i] = [y][x]
      }
  }

  *nb_neighbours = count;
  return neighbors;
}

