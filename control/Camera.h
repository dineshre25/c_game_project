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
#include "../view/renders.h"
//nclude "../core/Game_info.h"
#include "../view/display.h"
#include "../view/renders.h"
//#include "../core/Character.h"


/**
 * struct Camera
 * @brief
 * The center of view can be attached to a character (not local)
 * Window is not handled locally but provided to the Camera
 */
typedef struct {
    unsigned char fps;
    sfRenderWindow* pwindow;

    //char* filename_bkgrd;					// Filename to the background image

    Point* pview_center;//
    float scale;
    sfVector2f* ref;

    int fhitbox_visible;// Flag if the hitbox are visible
} Camera;


//Constructors/Destructors
Camera* new_camera_default(sfRenderWindow* pwindow);
Camera* new_camera(sfRenderWindow* pwindow, unsigned char fps);
void free_camera(Camera* pcamera);

// Getters/Setters
unsigned char get_fps_camera(Camera* pcamera);
void set_fps_camera(Camera* pcamera, unsigned char fps);

sfRenderWindow* get_window_camera(Camera* pcamera);
void set_window_camera(Camera* pcamera, sfRenderWindow* pwindow);

Point* get_view_center_level(Camera* pcamera);
void set_view_center_level(Camera* pcamera, Point* ppoint);

float get_scale_camera(Camera* pcamera);
void set_scale_camera(Camera* pcamera, float scale);

float get_ref_camera(Camera* pcamera);
void set_ref_camera(Camera* pcamera, sfVector2f* ref);

// Methods

void render_map_camera(Camera* pcamera, Map* pmap);
void render_character_camera(Camera* pcamera, Character* pcharacter);
void render_point_camera(Camera* pcamera, Point* ppoint);



#endif /* CAMERA_H_ */
