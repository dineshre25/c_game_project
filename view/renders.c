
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

void render_animation(Animation* panimation, sfVector2f position, sfRenderWindow* pwindow, float scalex, float scaley, int dirx, sfTexture* ptexture, sfSprite* psprite, int debug) {
    if (panimation==NULL || pwindow==NULL || ptexture==NULL || psprite==NULL){
        fprintf(stderr, "render_animation: NULL pointer (panimation or pwindow or ptexture or psprite)\n");
        return;
    }

    // Choice of the frame in sprite sheet
    sfIntRect rect_frame;
    printf("sfVector2f x : %d\n", get_start_x(panimation) + panimation->marginx1 + panimation->w * (unsigned int)floor(panimation->dt/panimation->duration*panimation->nb_sprites));
    printf("sfVector2f y : %d\n", get_start_y(panimation) + panimation->marginy1);
    printf("sfVector2f wadj : %d\n", get_width(panimation) - panimation->marginx2);
    printf("sfVector2f hadj : %d\n", get_height(panimation) - panimation->marginy2);
    set_IntRectangle(&rect_frame,(sfVector2f){
                                            get_start_x(panimation) + panimation->marginx1 + panimation->w * (unsigned int)floor(panimation->dt/panimation->duration*panimation->nb_sprites),
                                            get_start_y(panimation) + panimation->marginy1
                                        },
                                        get_width(panimation) - panimation->marginx2,
                                        get_height(panimation) - panimation->marginy2
                                        );
    
    sfSprite_setTextureRect(psprite,rect_frame);
    // Set the position of the sprite

    // Set pos on window
    set_Position_Sprite(psprite, position);

    //Set scale
    //sfSprite_setScale(psprite,
    //                  (sfVector2f){
    //                        scale/**panimation->dir*/ / (panimation->w),
    //                        scale / (panimation->h)
    //                });
    // TODO
    sfSprite_setScale(psprite,
                      (sfVector2f){
                            scalex*panimation->dir*dirx / (panimation->w-panimation->marginx1-panimation->marginx2),
                            scaley / (panimation->h-panimation->marginy1-panimation->marginy2)
                    });

    // Render to the window
    sfRenderWindow_drawSprite(pwindow, psprite, NULL);





    // Render a point at the same position


    if (debug){

        sfRectangleShape *box_animation_uncut = sfRectangleShape_create();
        sfRectangleShape_setPosition(box_animation_uncut, (sfVector2f){
                                                get_start_x(panimation) + panimation->w * floor(panimation->dt/panimation->duration*panimation->nb_sprites),
                                                get_start_y(panimation) + panimation->h
                                            });// upper left corner
        sfRectangleShape_setSize(box_animation_uncut, (sfVector2f){get_width(panimation), get_height(panimation)});
        sfRectangleShape_setOutlineColor(box_animation_uncut, sfGreen);
        sfRectangleShape_setOutlineThickness(box_animation_uncut, 1);
        sfRectangleShape_setFillColor(box_animation_uncut, sfColor_fromRGBA(255, 0, 0,0));
        sfRenderWindow_drawRectangleShape(pwindow, box_animation_uncut, NULL);

        //Set scale
        sfSprite_setScale(psprite,
                        (sfVector2f){
                                scalex*panimation->dir / (panimation->w),
                                scaley / (panimation->h)
                        });

        /////////////////
        sfRectangleShape *box_animation_with_margins = sfRectangleShape_create();
        sfRectangleShape_setPosition(box_animation_with_margins,(sfVector2f){
                                                get_start_x(panimation) + panimation->marginx1 + panimation->w * floor(panimation->dt/panimation->duration*panimation->nb_sprites),
                                                get_start_y(panimation) + panimation->marginy1 + panimation->h
                                            });// upper left corner
        sfRectangleShape_setSize(box_animation_with_margins, (sfVector2f){
                                                get_width(panimation) - panimation->marginx2,
                                                get_height(panimation) - panimation->marginy2
                                            });
        sfRectangleShape_setOutlineColor(box_animation_with_margins, sfRed);
        sfRectangleShape_setOutlineThickness(box_animation_with_margins, 1);
        sfRectangleShape_setFillColor(box_animation_with_margins, sfColor_fromRGBA(255, 0, 0,0));
        sfRenderWindow_drawRectangleShape(pwindow, box_animation_with_margins, NULL);

        //Set scale
        sfSprite_setScale(psprite,
                        (sfVector2f){
                                scalex*panimation->dir*dirx / (panimation->w),
                                scaley / (panimation->h)
                        });


        // Delete
        sfRectangleShape_destroy(box_animation_uncut);
        sfRectangleShape_destroy(box_animation_with_margins);
    }

}



/**
 * @brief
 * Renders an AnimationGroup at a position in the window
 * \position (in pixels)
 */
void render_animation_group(AnimationGroup* panimation_group, sfVector2f position, sfRenderWindow* pwindow, float scalex, float scaley, int debug) {
    if (panimation_group==NULL || pwindow==NULL){
        printf("render_animation_group: NULL pointer (panimation_group or pwindow)\n");
        return;
    }
    Animation* panimation=get_active(panimation_group);
    sfVector2f nw_position=(sfVector2f){position.x+(1-panimation->dir*panimation_group->dir)/2*scalex, position.y};
    render_animation(panimation, nw_position, pwindow, scalex, scaley, panimation_group->dir, panimation_group->ptexture, panimation_group->psprite, debug);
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
void render_character(Character* pcharacter, sfVector2f position, sfRenderWindow* pwindow, float scale, int debug) {
    //printf("render_character\n");
    if (pcharacter==NULL || pwindow==NULL){
        printf("render_character : NULL pointer (pcharacter or pwindow)\n");
        return ;
    }
    render_animation_group(pcharacter->panimation_group, position, pwindow, scale * pcharacter->phit_box->width, scale * pcharacter->phit_box->height, debug);

    if (debug){
        render_hitbox(pcharacter->phit_box, position, pwindow, scale, debug);
    }
}




/**
 * @brief
 * Renders the map block by block stored in the sprites array in map
 * @param[in] : /Map to be rendered and the window: Map *m, window *p
 */
void render_map(Map *m,sfRenderWindow* pwindow, Point *pview_center, float scale, sfVector2f ref, int debug) {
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
void render_hitbox(Hitbox* hit, sfVector2f position, sfRenderWindow* pwindow, float scale, int debug) {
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
