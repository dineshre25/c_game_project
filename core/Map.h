//
// Created by Friday on 2/4/25.
//

#ifndef MAP_H
#define MAP_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "debug.h"
#include "Game_info.h"
#include "Point.h"
#include "Block.h"

#include <SFML/Graphics.h>
#include "../control/Camera.h"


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
    char *background_image;
    int width; // width in meters
    int height; // height in meters
    int height; //nb of blocks in height
    int nb_blocks; //nb of blocks in the map
    
    // For rendering stores the textures and sprites
    sfTexture **textures;
}Map;


Map* init_map_default();
Map* init_map(const int l, const int w, const char *image);
void set_map_image(Map*m, const char *image);

//void generate_texture(Map *m,Block* b);

Map * load_map(const char * filename, Camera *c);


void update_sprites(Map *m,Camera *c); //used in render_map

void print_map(Map *m);
void free_map(Map *m);

Block** get_neighbours(Map* m, Hitbox* hit, int* nb_neighbours);



#endif /* MAP_H */
