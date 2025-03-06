/*
 * Level.h
 */



#ifndef LEVEL_H_
#define LEVEL_H_



#include <time.h>
#include <stdio.h>
#include <stdlib.h>

#include "../core/Map.h"
#include "../core/Character.h"
#include "../core/Game_info.h"
#include "../core/Point.h"



/**
* struct Level
* @brief
* Will manage the mainloop, gravity, time, a map of the level and the characters in our game
*/
typedef struct {
    unsigned char fps;
    Map* pmap;						// Map of the level
    Character** pcharacters;           		    // Pointer to the characters
    unsigned int nb_characters;           		// Actual number of characters

    char* filename_bkgrd;					// Filename to the background image
}Level;


//Constructors/Destructors
Level* new_level_default();
Level* new_level(unsigned char fps, Map* pmap, Character** pcharacters,
    unsigned int nb_characters, char* filename_bkgrd);
void free_level(Level* plevel);


// Methods

int collision_character_left(Level * plevel, Character * character);
int collision_character_top(Level * plevel, Character * character);
int collision_character_right(Level * plevel, Character * character);
int collision_character_bottom(Level * plevel, Character * character);


void iterate(Level* plevel, double dt); // dt = time

void main_loop(Level* plevel, unsigned int steps);



#endif /* LEVEL_H_ */
