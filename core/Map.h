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
    int direction;

    
}Map;


Map* init_map(const int w, const int h, const char *image);
void set_map_image(Map*m, const char *image);

Map * load_map(const char * filename);
Map * map_infinite(Map *m, Hitbox *c); //used for infinite maps

//for debugging
void print_map(Map *m);

//free functions
void free_map(Map *m);
void free_map_pointer(Map *m); //used for infinite maps


//collision functions
Block** get_neighbours(Map* m, Hitbox* hit, int* nb_neighbours);
uint8_t solve_collisions(Map* pamp, Hitbox* phitbox);// Depreciated
uint8_t get_neighbours_collisions(Map* pmap, Hitbox* phitbox);


//coin functions
void generate_block_coin(Map* pmap);
void collect_coin(Map* pmap, Character* pcharacter, int i, int j);
int find_collisions_coin(Block* pblock, Character* pcharacter);

#endif /* MAP_H */
