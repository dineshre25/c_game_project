
#include "renders.h"
#include "../core/Game_info.h"
#include "../core/Map.h"


/**
 * @brief
 * Renders an Animation at a position in the window
 * @[in]
 * \panimation: animation to be rendered
 * \pwindow: window to be rendered
 * \position: where to be rendered on the screen (in pixels, upper left corner of the sprite)
 * \ptexture and  \psprite are from the animation group,
 */

void render_animation(Animation* panimation, sfVector2f position, sfRenderWindow* pwindow, float scale, sfTexture* ptexture, sfSprite* psprite) {
    //printf("render_animation\n");
    if (panimation==NULL || pwindow==NULL || ptexture==NULL || psprite==NULL){
        fprintf(stderr, "render_animation: NULL pointer (panimation or pwindow or ptexture or psprite)\n");
        return;
    }
    // Choice of the frame in sprite sheet
    sfIntRect *rect_frame=create_IntRectangle(
                                        (sfVector2f){
                                            get_start_x(panimation) + panimation->marginx1 + panimation->w * floor(panimation->dt/panimation->duration*panimation->nb_sprites),
                                            get_start_y(panimation) + panimation->marginy1 + panimation->h
                                        },
                                        get_width(panimation) - panimation->marginx2,
                                        get_height(panimation) - panimation->marginy2
                                        );
    //printf("#######render_animation\n");
    //printf("######get_start_x %d\n", get_start_x(panimation));
    //printf("######w %d\n", get_width(panimation));
    //printf("######marginx1 %d\n", panimation->marginx1);
    //printf("######dt %f\n", get_dt_animation(panimation));
    //printf("######duration %f\n", get_duration(panimation));
    //printf("######nb_sprites %d\n", get_nb_sprites(panimation));
    //printf("######x1 %f\n", get_start_x(panimation) + panimation->marginx1 + panimation->w * floor(panimation->dt/panimation->duration*panimation->nb_sprites));
    set_IntRectangle_To_Sprite(rect_frame, psprite);
    // Set the position of the sprite

    // Set pos on window
    //TODO is it the left_upper corner ?
    set_Position_Sprite(psprite, position);

    //Set scale
    sfSprite_setScale(psprite,
                      (sfVector2f){
                            scale / (panimation->w),
                            scale / (panimation->h)
                    });
    // TODO
    /*sfSprite_setScale(psprite,
                      (sfVector2f){
                            scale / (panimation->w-panimation->marginx1-panimation->marginx2),
                            scale / (panimation->h-panimation->marginy1-panimation->marginy2)
                    });*/

    // Render to the window
    sfRenderWindow_drawSprite(pwindow, psprite, NULL);





    // Render a point at the same position


    /*sfRectangleShape *box = sfRectangleShape_create();

    sfRectangleShape_setPosition(box, (sfVector2f){position.x-10, position.y-10});// upper left corner
    sfRectangleShape_setSize(box, (sfVector2f){20, 20});

    sfRenderWindow_drawRectangleShape(pwindow, box, NULL);

    sfRectangleShape_destroy(box);
*/

}



/**
 * @brief
 * Renders an AnimationGroup at a position in the window
 * \position (in pixels)
 */
void render_animation_group(AnimationGroup* panimation_group, sfVector2f position, sfRenderWindow* pwindow, float scale) {
    if (panimation_group==NULL || pwindow==NULL){
        printf("render_animation_group: NULL pointer (panimation_group or pwindow)\n");
        return;
    }
    render_animation(get_active(panimation_group), position, pwindow, scale, panimation_group->ptexture, panimation_group->psprite);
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
void render_character(Character* pcharacter, sfVector2f position, sfRenderWindow* pwindow, float scale) {
    //printf("render_character\n");
    if (pcharacter==NULL || pwindow==NULL){
        printf("render_character : NULL pointer (pcharacter or pwindow)\n");
        return ;
    }
    render_animation_group(pcharacter->panimation_group, position, pwindow, scale * pcharacter->phit_box->height);
    //render_hitbox(pcharacter->phit_box, pwindow, position, factor);
}




/**
 * @brief
 * Renders the map block by block stored in the sprites array in map
 * @param[in] : /Map to be rendered and the window: Map *m, window *p
 */
void render_map(Map *m,sfRenderWindow* pwindow, Point *pview_center, float scale, sfVector2f ref) {
    //printf("render_map_camera\n");
    if (m == NULL || pwindow == NULL || pview_center == NULL) {
        printf("render_map : NULL pointer (map or pwindow or pview_center)\n");
        return;
    }

    // Check if the window size has changed
    // If so, update the pixel scale and sprites
    // This is a simple way to check for window resize
    /*
	static Point last_point = {0, 0}; // Static variable to store the last size
    static float last_scale = 0; // Static variable to store the last scale

    Point current_point = *pview_center;
     if (current_point.x != last_point.x || current_point.y != last_point.y || last_scale != scale) {
        last_scale = scale;
        last_point.x = current_point.x;
        last_point.y = current_point.y;
        update_sprites(m, pview_center, scale);
     }
    */
    // Render the background image
    //update_sprites(m, pview_center, scale);
    int i,j;
    for(i=0; i<m->width/BLOCK_SIZE; i++){
        for(j=0; j<m->height/BLOCK_SIZE; j++){
            if (m->blocks[i][j]!=NULL) {
                sfVector2f position = {((m->blocks[i][j]->p->x)-(pview_center->x))*(scale) + ref.x,
                                       ((m->blocks[i][j]->p->y)-(pview_center->y))*(scale) + ref.y};
                sfSprite_setPosition(m->blocks[i][j]->sprite,position);
                float sprite_scale=(BLOCK_SIZE*scale)/((float)32);
                sfSprite_setScale(m->blocks[i][j]->sprite, (sfVector2f){sprite_scale,sprite_scale});
                sfRenderWindow_drawSprite(pwindow, m->blocks[i][j]->sprite, NULL);
                //render_hitbox(m->blocks[i][j]->h, position, pwindow, scale);
            }
        }
    }
}


/**
 * @brief
 * Renders hitbox
 * \position position (uppper left corner) of the sprite (in pixels)
 */
void render_hitbox(Hitbox* hit, sfVector2f position, sfRenderWindow* pwindow, float scale) {
    if (hit!=NULL && pwindow!=NULL){
        sfRectangleShape *box = sfRectangleShape_create();

        sfRectangleShape_setPosition(box, position);// upper left corner
        sfRectangleShape_setSize(box, (sfVector2f){hit->width*scale, hit->height*scale});
        sfRectangleShape_setOutlineColor(box, sfGreen);
        sfRectangleShape_setOutlineThickness(box, 1);
        sfRectangleShape_setFillColor(box, sfColor_fromRGBA(255, 0, 0,0));
        sfRenderWindow_drawRectangleShape(pwindow, box, NULL);

        sfRectangleShape_destroy(box);
    }
}
