
#include "renders.h"
#include "../core/Game_info.h"


/**
 * @brief
 * Renders an Animation at a position in the window
 * @[in]
 * \panimation: animation to be rendered
 * \pwindow: window to be rendered
 * \position: where to be rendered on the screen (in pixels)
 * \ptexture and  \psprite are from the animation group,
 */

void render_animation(Animation* panimation, sfVector2f position, sfTexture* ptexture, sfSprite* psprite, Camera* pcamera) {
    sfRenderWindow* pwindow=pcamera->pwindow;
    if (panimation!=NULL && pwindow!=NULL){
        // Creates Texture and Sprites if NULL
        int flag=0;// Flag to knwo if the texture and sprite has to be deleted
        if (ptexture==NULL){
            ptexture=create_Texture(panimation->filename);
            psprite=create_Sprite(ptexture);
            flag=1;
        }

        // Choice of the frame in sprite sheet
        sfIntRect *rect_frame=create_IntRectangle(
                                            (sfVector2f){
                                                get_start_x(panimation) + panimation->w * floor(panimation->dt/panimation->duration*panimation->nb_sprites),
                                                get_start_y(panimation) + panimation->h
                                            },
                                            get_width(panimation),
                                            get_height(panimation)
                                            );

        set_IntRectangle_To_Sprite(rect_frame, psprite);
        // Set the position of the sprite

        // Set pos on window
        //TODO is it the left_upper corner ?
        position.x=(position.x-pcamera->pview_center->x)*pcamera->scale;
        position.y=(position.y-pcamera->pview_center->y)*pcamera->scale;
        set_Position_Sprite(psprite, position);

        //Set scale
    
        sfSprite_setScale(psprite,(sfVector2f){panimation->scale, panimation->scale});
		
        // Render to the window
        sfRenderWindow_drawSprite(pwindow, psprite, NULL);

        // Free
        if (flag){
            destroy_Sprite(psprite);
            destroy_Texture(ptexture);
        }
    }else{
        fprintf(stderr, "render_animation: NULL pointer (panimation or pwindow)\n");
    }
}



/**
 * @brief
 * Renders an AnimationGroup at a position in the window
 * \position (in pixels)
 */
void render_animation_group(AnimationGroup* panimation_group, sfVector2f position, Camera *pcamera) {
    if (panimation_group!=NULL){
        render_animation(get_active(panimation_group), position, panimation_group->ptexture, panimation_group->psprite, pcamera);
    }
}

/**
 * @brief
 * Renders the character at a position in the window.
 * @param[in] : Point \p position to be rendered
 * TODO
 */

/*void render_characters(Character* pcharacter, sfRenderWindow* pwindow, Point position, Map* pm) {
    if (pcharacter!=NULL && pwindow!=NULL){
        render_animation_group(pcharacter->panimation_group, pwindow, position*pm->scale->x+pm->);
    }
}*/

/**
 * @brief
 * Renders the character at a position in the window.
 * @param[in] : Point \p position to be rendered
 * \position : positon on the window (in pixels)
 */
void render_character(Character* pcharacter, Camera *pcamera) {
    if (pcharacter!=NULL && pcamera!=NULL){
        sfVector2f position = {pcharacter->pcoords->x,pcharacter->pcoords->y};
        render_animation_group(pcharacter->panimation_group, position, pcamera);
        render_hitbox(pcharacter->phit_box, pcamera);
    }
}




/**
 * @brief
 * Renders the map block by block stored in the sprites array in map
 * @param[in] : /Map to be rendered and the window: Map *m, window *p
 */
void render_map(Map *m,Camera *c) {
    if (m == NULL || c->pwindow == NULL) return;

    // Check if the window size has changed
    // If so, update the pixel scale and sprites
    // This is a simple way to check for window resize
	static Point last_point = {0, 0}; // Static variable to store the last size
    Point current_point = *(c->pview_center);
     if (current_point.x != last_point.x || current_point.y != last_point.y){
        last_point.x = current_point.x;
        last_point.y = current_point.y;
        update_sprites(m, c);
     }
    // Render the background image
    int i,j;
    for(i=0; i<m->width/BLOCK_SIZE; i++){
        for(j=0; j<m->height/BLOCK_SIZE; j++){
            if (m->blocks[i][j]!=NULL) {
              sfRenderWindow_drawSprite(c->pwindow, m->blocks[i][j]->sprite, NULL);
            }
        }
    }
	// Cleanup (destroy sprite and texture to avoid leaks), should be done later at the end
}


/**
 * @brief
 * Renders hitbox
 * \position (in pixels)
 */
void render_hitbox(Hitbox* hit, Camera *pcamera) {
    sfVector2f position = {((hit->point->x)-(pcamera->pview_center->x))*(pcamera->scale),
                                      ((hit->point->y)-(pcamera->pview_center->y))*(pcamera->scale)};
    sfRectangleShape *box = sfRectangleShape_create();
    sfRectangleShape_setPosition(box, position);
    sfRectangleShape_setSize(box, (sfVector2f){hit->width*pcamera->scale, hit->height*pcamera->scale});
    sfRectangleShape_setOutlineColor(box, sfGreen);
    sfRectangleShape_setOutlineThickness(box, 1);
    sfRenderWindow_drawRectangleShape(pcamera->pwindow, box, NULL);
    sfRectangleShape_destroy(box);
}
