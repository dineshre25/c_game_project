

#include "Camera.h"


Camera* new_camera_default(sfRenderWindow* pwindow){

    Camera* pcamera = (Camera*)malloc(sizeof(Camera));
    if(pcamera == NULL) {
        fprintf(stderr, "new_level_defaut - malloc failure\n");
        return NULL;
    }

    pcamera->pwindow=pwindow;
    pcamera->fps = 30;

    pcamera->pview_center=init_at_origin();
    pcamera->scale=200;

    pcamera->fhitbox_visible=1;// 1 for testing

    return pcamera;
}

Camera* new_camera(sfRenderWindow* pwindow, unsigned char fps){

    Camera* pcamera = (Camera*)malloc(sizeof(Camera));
    if(pcamera == NULL) {
        fprintf(stderr, "new_level_defaut - malloc failure\n");
        return NULL;
    }

    pcamera->pwindow=pwindow;
    pcamera->fps = fps;

    pcamera->pview_center=init_at_origin();
    pcamera->scale = 200
    ;
    pcamera->fhitbox_visible=1;// 1 for testing

    return pcamera;
}

void free_camera(Camera* pcamera){
    destroy_Window(pcamera->pwindow);
    free_point(pcamera->pview_center);
    free(pcamera);
}

// Getters/Setters
unsigned char get_fps_camera(Camera* pcamera){
    return pcamera->fps;
}

void set_fps_camera(Camera* pcamera, unsigned char fps){
    pcamera->fps=fps;
}


sfRenderWindow* get_window_camera(Camera* pcamera){
    return pcamera->pwindow;
}

void set_window_camera(Camera* pcamera, sfRenderWindow* pwindow){
    pcamera->pwindow=pwindow;
}

Point* get_view_center_level(Camera* pcamera){
    return pcamera->pview_center;
}

void set_view_center_level(Camera* pcamera, Point* ppoint){
    pcamera->pview_center=ppoint;
}

float get_scale_camera(Camera* pcamera){
    return pcamera->scale;
}

void set_scale_camera(Camera* pcamera, float scale){
    pcamera->scale=scale;
}


// Methods

void render_map_camera(Camera* pcamera, Map* pmap){
    render_map(pmap, pcamera->pwindow, pcamera->pview_center, pcamera->scale);
}

void render_character_camera(Camera* pcamera, Character* pcharacter){
    sfVector2f position = {((pcharacter->pcoords->x)-(pcamera->pview_center->x))*(pcamera->scale),
                        ((pcharacter->pcoords->y)-(pcamera->pview_center->y))*(pcamera->scale)};

    render_character(pcharacter, position, pcamera->pwindow, pcamera->scale); 
    if (pcamera->fhitbox_visible){
<<<<<<< HEAD
        /*sfVector2f position = {((pcharacter->phit_box->point->x)-(pcamera->pview_center->x))*(pcamera->scale),
                            ((pcharacter->phit_box->point->y)-(pcamera->pview_center->y))*(pcamera->scale)};*/
        render_hitbox(pcharacter->phit_box, pcamera->pwindow, position, pcamera->scale);
=======
        render_hitbox(pcharacter->phit_box,
                      pcamera->pwindow,
                      to_sfVector2f(*deltap), pcamera->scale * get_active(pcharacter->panimation_group)->scale);
>>>>>>> fa7cc88 (Better makefile)
    }
}

/***
 * Not used
 */
void render_hitbox_camera(Camera* pcamera, Hitbox* phitbox){
    Point* deltap=substract(phitbox->point, pcamera->pview_center);
    scale_point(deltap, pcamera->scale);

    render_hitbox(phitbox, pcamera->pwindow, to_sfVector2f(*deltap), pcamera->scale);
}

void render_point_camera(Camera* pcamera, Point* ppoint){
    ;
}


