/*
 * Camera.c
 */


#include "Camera.h"


Camera* new_camera_default(sfRenderWindow* pwindow){

    Camera* pcamera = (Camera*)malloc(sizeof(Camera));
    if(pcamera == NULL) {
        fprintf(stderr, "new_level_defaut - malloc failure\n");
        return NULL;
    }

    pcamera->fps = 24;
    pcamera->pwindow=pwindow;

    pcamera->pview_center=init_at_origin();

    pcamera->scale = 10;
    pcamera->ref = (sfVector2f*)malloc(sizeof(sfVector2f));
    pcamera->ref->x=50;
    pcamera->ref->y=0;

    pcamera->fhitbox_visible=0;

    return pcamera;
}

Camera* new_camera(sfRenderWindow* pwindow, unsigned char fps){

    Camera* pcamera = (Camera*)malloc(sizeof(Camera));
    if(pcamera == NULL) {
        fprintf(stderr, "new_level_defaut - malloc failure\n");
        return NULL;
    }

    pcamera->fps = fps;
    pcamera->pwindow=pwindow;

    pcamera->pview_center=init_at_origin();

    pcamera->scale = 10;
    pcamera->ref = (sfVector2f*)malloc(sizeof(sfVector2f));
    pcamera->ref->x=50;
    pcamera->ref->y=0;

    pcamera->fhitbox_visible=0;

    return pcamera;
}

void free_camera(Camera* pcamera){
    free_point(pcamera->pview_center);
    free(pcamera->ref);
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


/*
 * Methods
 */

/*
 * TODO
 */
void render_map_camera(Camera* pcamera, Map* pmap){
    Point deltap;
    render_map(pmap, pcamera->pwindow, pcamera->scale);
}

void render_character_camera(Camera* pcamera, Character* pcharacter){
    Point* deltap=substract(pcharacter->pcoords, pcamera->pview_center);
    scale_point(deltap, pcamera->scale);
    render_character(pcharacter, pcamera->pwindow, to_sfVector2f(*deltap), pcamera->scale);

    if (pcamera->fhitbox_visible){
        render_hitbox(pcharacter->phit_box, pcamera->pwindow, to_sfVector2f(*deltap), pcamera->scale);
    }
}

void render_point_camera(Camera* pcamera, Point* ppoint){
    ;
}


