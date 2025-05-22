/*
 * Camera.h
 */



#ifndef CAMERA_H_
#define CAMERA_H_



#include <SFML/Graphics.h>


#include "../core/debug.h"
#include "../view/renders.h"
//nclude "../core/Game_info.h"
#include "../view/display.h"
#include "../core/Character.h"
#include "../core/Map.h"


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

    Point* pview_center;//center of the camera's screen frame
    float scale; //scale of the camera in pixels/meter
    sfVector2f ref; //reference point for the camera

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
void update_camera(Camera* pcamera, Point camera_position);

void render_map_camera(Camera* pcamera, Map* pmap);
void render_character_camera(Camera* pcamera, Character* pcharacter);
void render_hitbox_camera(Camera* pcamera, Hitbox* phitbox);
void render_point_camera(Camera* pcamera, Point* ppoint);



#endif /* CAMERA_H_ */
