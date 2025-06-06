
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
  m->direction = 0; // Default direction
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
/*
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
*/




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
    printf("done map\n");
    fclose(f);
    

    return m;
}



Map * map_infinite(Map *m, Hitbox *c) {
    if(m == NULL) {
        m=load_map(RandomMapPaths[10]);
        set_to(c->point, m->start->p->x, m->start->p->y); // Initialize character position
    }
    if(c->point->y <= 20.0) { //load a new map if the character is below 20m threshold
        srand(time(NULL));
        int random = rand() % 4 ; // Random number between 0 and 3
        Map * new_map= load_map(RandomMapPaths[random]);
        
        printf("Loading map %s\n", RandomMapPaths[random]);
    
        int xmax= m->width/BLOCK_SIZE;
        int ymax= new_map->height/BLOCK_SIZE + m->height/BLOCK_SIZE;

        Map *temp_map = init_map(m->width, (ymax * BLOCK_SIZE), m->background_image);
        
        temp_map->direction = m->direction; // Keep the same direction
        temp_map->nb_blocks = m->nb_blocks + new_map->nb_blocks; // Update the number of blocks
        temp_map->start = m->start; // Keep the same start block
        temp_map->finish = new_map->finish; // Update the finish block to the new map's finish  
   

        int dy= (new_map->height/BLOCK_SIZE);
        int i,j;

        // Copy the existing blocks to the new map
        for (i=0;i<xmax;i++){
            for(j=0;j<m->height/BLOCK_SIZE;j++){
                if(m->blocks[i][j]!=NULL){
                    temp_map->blocks[i][j+dy]= m->blocks[i][j];
                    set_to(temp_map->blocks[i][j+dy]->p, (i*BLOCK_SIZE), (j+dy)*BLOCK_SIZE);
                }
            }
        }
        
        // Copy the new blocks to the new map
        if(temp_map->direction == 0){
            temp_map->direction = 1; // Change direction to right
            
            for (i=0;i<xmax;i++){
                for(j=0;j<new_map->height/BLOCK_SIZE;j++){
                    if(new_map->blocks[(xmax-i-1)][j]!=NULL){
                        temp_map->blocks[i][j] = new_map->blocks[(xmax-i-1)][j];
                        new_map->blocks[(xmax-i-1)][j]= NULL; // Clear the block in the new map
                        set_to(temp_map->blocks[i][j]->p, i*BLOCK_SIZE, j*BLOCK_SIZE);
                    }
                }
            }
            

        }else if (temp_map->direction == 1){
            temp_map->direction = 0; // Change direction to left
            for (i=0;i<xmax;i++){
                for(j=0;j<new_map->height/BLOCK_SIZE;j++){
                    if(new_map->blocks[i][j]!=NULL){
                        temp_map->blocks[i][j] = new_map->blocks[i][j];
                        new_map->blocks[i][j]= NULL; // Clear the block in the new map
                        set_to(temp_map->blocks[i][j]->p, i*BLOCK_SIZE, j*BLOCK_SIZE);
                    }
                }
            }
        }
        c->point->y += new_map->height;
        free_map_pointer(m); // Free the old map
        free_map_pointer(new_map); // Free the new map
        
        return temp_map;
    }
    //print_map(m); // Print the map for debugging
    
    return m; // Return the current map if no new map is loaded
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
        printf("0");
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
 * frees the map pointer
 * @param[in] : /Map to be freed
 */
void free_map_pointer(Map *m){
  if(m==NULL) return;
  int x=m->width/BLOCK_SIZE;
  
  for(int i=0; i<x; i++){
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
 * @param hit hitbox of the character
 * @param nb_neighbours number of neighbour blocks
 * @return list of neighbours blocks
 */
Block** get_neighbours(Map* m, Hitbox* hit, int* nb_neighbours) {
    if (hit == NULL || m == NULL || nb_neighbours == NULL) {
        printf("get_blocks_in_hitbox - at least one parameter is null\n");
        return NULL;
    }

    int ip =(int)(hit->point->x / BLOCK_SIZE);
    int jp = (int)(hit->point->y / BLOCK_SIZE);

    int xmax = ip+2;
    int xmin = ip-2;
    int ymax = jp + (hit->height / BLOCK_SIZE) + 2;
    int ymin = jp-2;

    int nb = 4*((hit->height/BLOCK_SIZE) + 4);

  Block** blocks = calloc(nb ,sizeof(Block*));

  *nb_neighbours = 0;
  for (int i = xmin; i<= xmax; i++) {
      for (int j = ymin; j <= ymax; j++) {
        if(m->blocks[i][j] != NULL){
          blocks[*(nb_neighbours)] = m->blocks[i][j];
          (*(nb_neighbours))++;
		}
      }
  }
  blocks = realloc(blocks, (*nb_neighbours) * sizeof(Block*));
  if (blocks == NULL) {
      printf("Memory allocation failed for blocks\n");
      return NULL;
  }
  if (*nb_neighbours == 0) {
      free(blocks);
      return NULL; // No neighbours found
  }

    return blocks;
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



