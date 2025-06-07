//
// Created by Friday on 2/4/25.
//

#ifndef MAP_H
#define MAP_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "debug.h"
#include "Game_info.h"
#include "Point.h"
#include "Block.h"


#include "Character.h"

#include <SFML/Graphics.h>




/**
* struct Map
* @brief:
* Used to descibe a Map
* it contains a matrix of blocks, dimensions of the map in meters, number of blocks
* and the background image and the textures that are reused for the blocks
* intergrated in a map
*it can be animated of not, depends on if the Animation pointer in NULL or not
*/
typedef struct {
    Block *** blocks; // 2D block matrix
    char *background_image; // path to the background image
    int width; // width in meters
    int height; // height in meters
    int nb_blocks; //nb of blocks in the map

	Block * start; //start block of the map
    Block * finish; //finish block of the map

    // For rendering stores the textures and sprites
    sfTexture **textures;
}Map;


Map* init_map_default();
Map* init_map(const int l, const int w, const char *image);
void set_map_image(Map*m, const char *image);

Map * load_map(const char * filename);


void update_sprites(Map *m, Point *pview_center, float scale); //used in render_map

void free_map(Map *m);

Block** get_neighbours(Map* m, Hitbox* hit, int* nb_neighbours);
uint8_t solve_collisions(Map* pamp, Hitbox* phitbox);// Depreciated
uint8_t get_neighbours_collisions(Map* pmap, Hitbox* phitbox);

typedef struct {
    int i;
    int j;
} Position_coin;

void generate_coins(Map* pmap);
void collect_coin(Map* pmap, Character* pcharacter, int i, int j);
int find_collisions_coin(Block* pblock, Character* pcharacter);

Position_coin* find_possible_coin_positions(Map* map, int* out_count);
Position_coin* find_coin_position(Map *map, unsigned char *nb_coin);
void generate_block_coin(Map* pmap);

#endif /* MAP_H */
