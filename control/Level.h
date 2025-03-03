/*
 * Level.h
 */



#ifndef LEVEL_H_
#define LEVEL_H_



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
    Map* pmap;						// Map of the level
    Character** pcharacters;           		        // Pointer to the characters
    unsigned int nb_characters;           		        // Pointer to the characters
}Level;


//Constructors/Destructors
Level* new_level_default();


// Methods
void main_loop(Level* plevel);



#endif /* LEVEL_H_ */
