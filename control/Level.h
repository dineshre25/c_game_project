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


// Methods
void iterate(Level* plevel, double dt);
void main_loop(Level* plevel, unsigned int steps);



#endif /* LEVEL_H_ */
