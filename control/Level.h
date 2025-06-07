/*
 * Level.h
 */



#ifndef LEVEL_H_
#define LEVEL_H_



#include <SFML/Graphics.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>


#include "../core/debug.h"
#include "Camera.h"
#include "../core/Map.h"
#include "../core/Character.h"
#include "../view/display.h"
#include "../view/menu.h"
//#include "../view/renders.h"


/**
 * struct Level
 * @brief
 * Will manage the mainloop, gravity, time, a map of the
 * level and the characters in our game
 * Window is not handled locally but provided to Level
 */
typedef struct {
    int id;
    sfRenderWindow* pwindow;
    
    Map* pmap;								// Map of the level
    Character** pcharacters;                // Pointer to the characters
    unsigned int nb_characters;           	// Actual number of characters
    Camera* pcamera;
}Level;


//Constructors/Destructors
Level* new_level_default(sfRenderWindow* pwindow);
//Level* new_level(sfRenderWindow* pwindow, unsigned char fps, Map* pmap, Character** pcharacters, unsigned int nb_characters);
void free_level(Level* plevel);
Level* new_level(sfRenderWindow* pwindow, unsigned int level);

// Getters/Setters
//unsigned char get_fps_level(Level* plevel);
//void set_fps_level(Level* plevel, unsigned char fps);

// Methods
void render_level(Level* plevel);
void iterate(Level* plevel, double dt); // dt = time
int main_loop(Level* plevel, unsigned int steps);
void manage_collisions(Level* plevel, Character* pcharacter, double dt);
void manage_key_inputs(Level* plevel, Character* pcharacter, double dt);



#endif /* LEVEL_H_ */
