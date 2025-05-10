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


/**
* struct Map
* @brief:
* Used to descibe a block
* intergrated in a map
*it can be animated of not, depends on if the Animation pointer in NULL or not
*/
typedef struct {
    Block *** blocks;
    char *background_image;
    int width; //nb of blocks in width
    int height; //nb of blocks in height
    int nb_sprites;
    sfVector2f factor;
    sfVector2f scale;
    sfVector2f ref;

    // For rendering stores the textures and sprites
    sfTexture **textures;
    sfSprite **sprites;
}Map;


Map* init_map_default();
Map* init_map(const int l, const int w, const char *image);
void set_map_image(Map*m, const char *image);

//void generate_texture(Map *m,Block* b);

Map * load_map(const char * filename, sfRenderWindow *window);

void set_pixel_scale(Map *m,sfRenderWindow *window);
void update_sprites(Map *m);

void print_map(Map *m);
void free_map(Map *m);

Block** get_neighbours(Map* m, Hitbox* hit, int* nb_neighbours);



#endif /* MAP_H */
