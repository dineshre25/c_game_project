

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

    pcamera->fhitbox_visible=0; // 1 for testing
    pcamera->fgrids_visible=0;  // 1 for testing
    pcamera->debug=0;           // 1 for testing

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
    pcamera->fhitbox_visible=0; // 1 for testing
    pcamera->fgrids_visible=0;  // 1 for testing
    pcamera->debug=0;           // 1 for testing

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
    //printf("render_map_camera\n");
    render_map(pmap, pcamera->pwindow, pcamera->pview_center, pcamera->scale,pcamera->ref, pcamera->debug);
}

/**
 * @brief
 * Renders the character of the level.
 * @param[in] : /camera and character to be rendered
 */
void render_character_camera(Camera* pcamera, Character* pcharacter){
    //printf("render_character_camera\n");
    //printf("(%f, %f)\n", pcamera->pview_center->x, pcamera->pview_center->y);
    //printf("(%f, %f)\n", pcharacter->pcoords->x, pcharacter->pcoords->y);
    sfVector2f position = {((pcharacter->pcoords->x)-(pcamera->pview_center->x))*(pcamera->scale) +pcamera->ref.x,
                        ((pcharacter->pcoords->y)-(pcamera->pview_center->y))*(pcamera->scale) + pcamera->ref.y};

    render_character(pcharacter, position, pcamera->pwindow, pcamera->scale, pcamera->debug);
    /*if (pcamera->fhitbox_visible){
        render_hitbox(pcharacter->phit_box, position, pcamera->pwindow, pcamera->scale, pcamera->debug);
    }
    if (pcamera->fgrids_visible){
        render_hitbox(pcharacter->phit_box, position, pcamera->pwindow, pcamera->scale, pcamera->debug);
    }*/
}


