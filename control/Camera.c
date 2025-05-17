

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
    Point deltap;
    render_map(pmap, pcamera);
}

void render_character_camera(Camera* pcamera, Character* pcharacter){

    Point* deltap=substract(pcharacter->pcoords, pcamera->pview_center);
    sfVector2f p = {(pcharacter->pcoords->x)*(pcamera->factor->x)+(pcamera->ref->x), (pcharacter->pcoords->y)*(pcamera->factor->y)+(pcamera->ref->y)};

    render_character(pcharacter, pcamera->pwindow, p, pcamera->scale); // Not sure about the pos
    if (pcamera->fhitbox_visible){
        sfVector2f p = {(pcharacter->phit_box->point->x)*(pcamera->factor->x)+(pcamera->ref->x), (pcharacter->phit_box->point->y)*(pcamera->factor->y)+(pcamera->ref->y)};

        render_hitbox(pcharacter->phit_box,pcamera->pwindow, p, pcamera->scale);
    }
}

void render_point_camera(Camera* pcamera, Point* ppoint){
    ;
}


