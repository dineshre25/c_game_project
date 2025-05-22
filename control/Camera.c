

#include "Camera.h"


Camera* new_camera_default(sfRenderWindow* pwindow){
    if (pwindow==NULL) return NULL;

    Camera* pcamera = (Camera*)malloc(sizeof(Camera));
    if (pcamera == NULL) {
        fprintf(stderr, "new_level_defaut - malloc failure\n");
        return NULL;
    }

    pcamera->pwindow=pwindow;
    pcamera->fps = 60;

    pcamera->pview_center=init_at_origin();
    pcamera->scale= 100;

    pcamera->fhitbox_visible=0;// 1 for testing

    pcamera->ref.x=0;
    pcamera->ref.y=0;
    /*
    pcamera->ref.x=(sfRenderWindow_getSize(pwindow).x)/2;
    pcamera->ref.y=(sfRenderWindow_getSize(pwindow).y)/2;
    */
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
    pcamera->scale = 100;
    pcamera->fhitbox_visible=0;// 1 for testing

    pcamera->ref.x=(sfRenderWindow_getSize(pwindow).x)/2;
    pcamera->ref.y=(sfRenderWindow_getSize(pwindow).y)/2;

    return pcamera;
}

void free_camera(Camera* pcamera){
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

void update_camera(Camera* pcamera, Point character_position){
    //update the camera position according to the character's position
    pcamera->pview_center->x=character_position.x;
    pcamera->pview_center->y=character_position.y;

    //update the reference to the center the camera
    pcamera->ref.x=(sfRenderWindow_getSize(pcamera->pwindow).x)/2;
    pcamera->ref.y=(sfRenderWindow_getSize(pcamera->pwindow).y)/2;
}


void render_map_camera(Camera* pcamera, Map* pmap){
    printf("render_map_camera\n");
    render_map(pmap, pcamera->pwindow, pcamera->pview_center, pcamera->scale,pcamera->ref);
}

void render_character_camera(Camera* pcamera, Character* pcharacter){
    printf("render_character_camera\n");
    printf("(%f, %f)\n", pcamera->pview_center->x, pcamera->pview_center->y);
    printf("(%f, %f)\n", pcharacter->pcoords->x, pcharacter->pcoords->y);
    sfVector2f position = {((pcharacter->pcoords->x)-(pcamera->pview_center->x))*(pcamera->scale) +pcamera->ref.x,
                        ((pcharacter->pcoords->y)-(pcamera->pview_center->y))*(pcamera->scale) + pcamera->ref.y};

    render_character(pcharacter, position, pcamera->pwindow, pcamera->scale); 
    if (pcamera->fhitbox_visible | 1){
        render_hitbox(pcharacter->phit_box, position, pcamera->pwindow, pcamera->scale /** get_active(pcharacter->panimation_group)->scale*/);
    }
}

/***
 * Not used
 */
/*void render_hitbox_camera(Camera* pcamera, Hitbox* phitbox){
    Point* deltap=substract(phitbox->point, pcamera->pview_center);
    scale_point(deltap, pcamera->scale);

    render_hitbox(phitbox, pcamera->pwindow, to_sfVector2f(*deltap), pcamera->scale);
}*/

void render_point_camera(Camera* pcamera, Point* ppoint){
    ;
}


