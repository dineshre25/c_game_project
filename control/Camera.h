/*
 * Camera.h
 */



#ifndef CAMERA_H_
#define CAMERA_H_



#include <SFML/Graphics.h>
#include <time.h>
#include <stdio.h>
#include <stdlib.h>


#include "../core/debug.h"
//nclude "../core/Game_info.h"
#include "../core/core_includes.h"
#include "../view/display.h"
#include "../view/renders.h"
//#include "../core/Character.h"


/**
 * struct Camera
 * @brief
 * The center of view can be attached to a character
 * Window is not handled locally but provided to the Camera
 */
typedef struct {
    unsigned char fps;
    sfRenderWindow* pwindow;

    Map* pmap;								// Map of the level
    Character** pcharacters;           		// Pointer to the characters
    unsigned int nb_characters;           	// Actual number of characters

    //char* filename_bkgrd;					// Filename to the background image

    Point* pview_center;
    float scale;
} Camera;


//Constructors/Destructors
Level* new_level_default(sfRenderWindow* pwindow);
Level* new_level(sfRenderWindow* pwindow, unsigned char fps, Map* pmap, Character** pcharacters, unsigned int nb_characters);
void free_level(Level* plevel);

// Getters/Setters
unsigned char get_fps_level(Level* plevel);
void set_fps_level(Level* plevel, unsigned char fps);

sfRenderWindow* get_window_level(Level* plevel);
void set_window_level(Level* plevel, sfRenderWindow* pwindow);

Point* get_view_center_level(Level* plevel);
void set_view_center_level(Level* plevel, Point* ppoint);

float get_scale_level(Level* plevel);
void set_scale_level(Level* plevel, float scale);

// Methods

//int collision_character_left(Level * plevel, Character * character);
//int collision_character_top(Level * plevel, Character * character);
//int collision_character_right(Level * plevel, Character * character);
//int collision_character_bottom(Level * plevel, Character * character);

void render_map(Map* pmap);
void render_character(Character* pcharacter);
void render_point(Point* ppoint);



#endif /* LEVEL_H_ */
