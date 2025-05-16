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
//nclude "../core/Game_info.h"
#include "../core/core_includes.h"
#include "Camera.h"
#include "../view/display.h"
#include "../view/menu.h"
#include "../view/renders.h"
//#include "../core/Character.h"


/**
 * struct Level
 * @brief
 * Will manage the mainloop, gravity, time, a map of the level and the characters in our game
 * Window is not handled locally but provided to Level
 */
typedef struct {
    unsigned char fps;
    sfRenderWindow* pwindow;
    
    Map* pmap;								// Map of the level
    Character** pcharacters;           		// Pointer to the characters
    unsigned int nb_characters;           	// Actual number of characters

    //char* filename_bkgrd;					// Filename to the background image

    Camera* pcamera;
}Level;


//Constructors/Destructors
Level* new_level_default(sfRenderWindow* pwindow);
Level* new_level(sfRenderWindow* pwindow, unsigned char fps, Map* pmap, Character** pcharacters, unsigned int nb_characters);
void free_level(Level* plevel);

// Getters/Setters
unsigned char get_fps_level(Level* plevel);
void set_fps_level(Level* plevel, unsigned char fps);

sfRenderWindow* get_window_level(Level* plevel);
void set_window_level(Level* plevel, sfRenderWindow* pwindow);


// Methods

//int collision_character_left(Level * plevel, Character * character);
//int collision_character_top(Level * plevel, Character * character);
//int collision_character_right(Level * plevel, Character * character);
//int collision_character_bottom(Level * plevel, Character * character);

void render_level(Level* plevel);
void iterate(Level* plevel, double dt); // dt = time
int main_loop(Level* plevel, unsigned int steps);



#endif /* LEVEL_H_ */
