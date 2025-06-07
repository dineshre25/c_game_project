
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
        printf("Map could not be initialized\n");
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
        
                m->blocks[i][j]->sprite = sfSprite_create();
                sfTexture *textypeblock=sfTexture_createFromFile(get_image_path(m->blocks[i][j]),NULL);
                
                sfSprite_setTexture(m->blocks[i][j]->sprite, textypeblock, sfTrue);

                if(m->blocks[i][j]->blocktype==Start) {
                   m->start = m->blocks[i][j];
                }
                if(m->blocks[i][j]->blocktype==Finish) {
                   m->finish = m->blocks[i][j];
                }
            }
        }
    }
    fclose(f);

    generate_coins(m); // Generate coins in the map

    return m;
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
  //destroy_TabTexture(m->textures, BLOCK_TYPE_SIZE);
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

    if(xmax >= m->width / BLOCK_SIZE) {
        xmax = m->width / BLOCK_SIZE - 1;
    }

    if(ymax >= m->height / BLOCK_SIZE) {
        ymax = m->height / BLOCK_SIZE - 1;
    }

    if(xmin < 0) {
        xmin = 0;
    }
    if(ymin < 0) {
        ymin = 0;
    }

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
uint8_t solve_collisions(Map* pmap, Hitbox* phitbox) {
    uint8_t register_=0;// Contains all the collisions with the neighbouring blocks
    int nb_neighbours=0;
    Block** pneighbours=get_neighbours(pmap, phitbox, &nb_neighbours);
    for (int i=0 ; i < nb_neighbours ; i++){
        if (pneighbours[i] != NULL && pneighbours[i]->h != NULL && pneighbours[i]->blocktype != Gold) {

            float deltas[4];
            uint8_t mask=find_collision(phitbox, pneighbours[i]->h, deltas);
            resolve_collision_to_closer(phitbox, deltas, mask, -1);


            register_ |= mask;
        }
    }
    free(pneighbours);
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




 /**
 * @brief
 * Generates gold coins (blocks of type Gold) in the map
 * The number of coins is determined by the map's dimensions.
 * Coins are placed randomly in the map, ensuring that they do not overlap with existing blocks.
 * @param pmap pointer to the map where coins will be generated
 * The function checks if the map pointer is NULL and returns if it is.
 */
void generate_coins(Map* pmap) {
    if(pmap == NULL) {
        printf("generate_block_coin - pmap null\n");
        return;
    }
    int nb_coin = (pmap->width + pmap->height) / 4;

    int i,j;

    while(nb_coin > 0) {
        i=rand() % (int)(pmap->width / BLOCK_SIZE);
        j=rand() % (int)(pmap->height / BLOCK_SIZE) -1; // -1 to avoid the last row which is usually empty
        if(pmap->blocks[i][j] == NULL && pmap->blocks[i][j + 1] != NULL
        && pmap->blocks[i][j+1]->blocktype != Lava
        && pmap->blocks[i][j+1]->blocktype != Water
        && pmap->blocks[i][j+1]->blocktype != Gold) {
            pmap->blocks[i][j] = generate_block(Gold, i, j);
            pmap->nb_blocks++;
            nb_coin--;
        }
    }
}


/**
 * @brief
 * Collects a coin from the map and updates the character's coin count.
 * The function checks if the character pointer is NULL and returns if it is.
 * @param pmap pointer to the map
 * @param pcharacter pointer to the character
 * @param i row index of the block
 * @param j column index of the block
 */
void collect_coin(Map* pmap, Character* pcharacter, int i, int j){
    if(pcharacter == NULL){
        printf("collect_coin - pointer nul\n");
        return;
    }

    if (pmap->blocks[i][j] == NULL) {
        // Pas de bloc à collecter ici
        return;
    }

    pcharacter->pcoin++;  // incrémente le compteur de pièces


    free_block(pmap->blocks[i][j]);     // libérer le bloc lui-même

    pmap->blocks[i][j] = NULL;     // supprimer la référence au bloc
}


/**
 * @brief
 * Checks for collisions between a block and a character.
 * If a collision is detected, it returns 1; otherwise, it returns 0.
 * @param pblock pointer to the block
 * @param pcharacter pointer to the character
 * @return 1 if there is a collision, 0 otherwise
 */
int find_collisions_coin(Block* pblock, Character* pcharacter) {
    int collision = 0; // Pas de collision au départ
    if (pblock != NULL && pblock->h != NULL && pblock->blocktype == Gold && find_collision(pcharacter->phit_box, pblock->h, NULL)) {
        collision = 1;  // Affecte 1 si collision avec une pièce
    }
    return collision;
}

