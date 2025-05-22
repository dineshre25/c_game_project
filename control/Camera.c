

#include "Camera.h"

/**
 * @brief
 * Creates a new camera as default
 * @param[in] : /Window and fps
 * @return : /Address of the Camera : Camera
 */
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

/**
 * @brief
 * Creates a new camera
 * @param[in] : /Window and fps
 * @return : /Address of the Camera : Camera
 */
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

/**
 * @brief
 * Frees the memory allocated by the Camera
 */
void free_camera(Camera* pcamera){
    free_point(pcamera->pview_center);
    free(pcamera);
}

// Getters/Setters

/**
 * @brief
 * Returns the fps of the camera
 * @param[in] : /Camera
 * @return : /fps of the camera
 */
unsigned char get_fps_camera(Camera* pcamera){
    return pcamera->fps;
}

/**
 * @brief
 * Sets the fps of the camera
 * @param[in] : /Camera and fps to be set
 */
void set_fps_camera(Camera* pcamera, unsigned char fps){
    pcamera->fps=fps;
}

/**
 * @brief
 * Returns the window of the camera
 * @param[in] : /Camera
 * @return : /window of the camera
 */
sfRenderWindow* get_window_camera(Camera* pcamera){
    return pcamera->pwindow;
}

/**
 * @brief
 * Sets the window of the camera
 * @param[in] : /Camera and window to be set
 */
void set_window_camera(Camera* pcamera, sfRenderWindow* pwindow){
    pcamera->pwindow=pwindow;
}

/**
 * @brief
 * Returns the view center of the camera
 * @param[in] : /Camera
 * @return : /view center of the camera
 */
Point* get_view_center_level(Camera* pcamera){
    return pcamera->pview_center;
}

/**
 * @brief
 * Sets the view center of the camera
 * @param[in] : /Camera and point to be set as view center
 */
void set_view_center_level(Camera* pcamera, Point* ppoint){
    pcamera->pview_center=ppoint;
}

/**
 * @brief
 * Returns the scale of the camera
 * @param[in] : /Camera
 * @return : /scale of the camera
 */
float get_scale_camera(Camera* pcamera){
    return pcamera->scale;
}

/**
 * @brief
 * Sets the scale of the camera
 * @param[in] : /Camera and scale
 */
void set_scale_camera(Camera* pcamera, float scale){
    pcamera->scale=scale;
}


// Methods

/**
 * @brief
 * Updates the camera position according to the character's position
 * @param[in] : /Camera and character position
 */
void update_camera(Camera* pcamera, Point character_position){
    //update the camera position according to the character's position
    pcamera->pview_center->x=character_position.x;
    pcamera->pview_center->y=character_position.y;

    //update the reference to the center the camera
    pcamera->ref.x=(sfRenderWindow_getSize(pcamera->pwindow).x)/2;
    pcamera->ref.y=(sfRenderWindow_getSize(pcamera->pwindow).y)/2;
}


/**
 * @brief
 * Renders the map and characters of the level.
 * @param[in] : /camera and map to be rendered
 */
void render_map_camera(Camera* pcamera, Map* pmap){
    printf("render_map_camera\n");
    render_map(pmap, pcamera->pwindow, pcamera->pview_center, pcamera->scale,pcamera->ref);
}

/**
 * @brief
 * Renders the character of the level.
 * @param[in] : /camera and character to be rendered
 */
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


