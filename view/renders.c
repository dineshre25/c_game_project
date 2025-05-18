
#include "renders.h"
#include "../core/Game_info.h"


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
       set_Position_Sprite(psprite, position);

        //Set scale

        sfSprite_setScale(psprite,(sfVector2f){panimation->scale * scale, panimation->scale * scale});

        // Render to the window
        sfRenderWindow_drawSprite(pwindow, psprite, NULL);





        // Render a point at the same position

        /*if (hit!=NULL && pwindow!=NULL){
            sfRectangleShape *box = sfRectangleShape_create();

            sfRectangleShape_setPosition(box, position);// upper left corner
            sfRectangleShape_setSize(box, (sfVector2f){hit->width*factor, hit->height*factor});
            sfRectangleShape_setOutlineColor(box, sfGreen);
            sfRectangleShape_setOutlineThickness(box, 1);
            sfRenderWindow_drawRectangleShape(pwindow, box, NULL);

            sfRectangleShape_destroy(box);
        }
        */

        sfRectangleShape *box = sfRectangleShape_create();

        sfRectangleShape_setPosition(box, (sfVector2f){position.x-10, position.y-10});// upper left corner
        sfRectangleShape_setSize(box, (sfVector2f){20, 20});

        sfRenderWindow_drawRectangleShape(pwindow, box, NULL);

        sfRectangleShape_destroy(box);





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
void render_animation_group(AnimationGroup* panimation_group, sfVector2f position, sfRenderWindow* pwindow, float scale) {  
    if (panimation_group!=NULL && pwindow!=NULL){
        render_animation(get_active(panimation_group), position, pwindow, scale, panimation_group->ptexture, panimation_group->psprite);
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
void render_character(Character* pcharacter,sfVector2f position, sfRenderWindow* pwindow, float scale) {
    if (pcharacter!=NULL && pwindow!=NULL){
        render_animation_group(pcharacter->panimation_group, position, pwindow, scale);
        //render_hitbox(pcharacter->phit_box, pwindow, position, factor);
    }
}




/**
 * @brief
 * Renders the map block by block stored in the sprites array in map
 * @param[in] : /Map to be rendered and the window: Map *m, window *p
 */
void render_map(Map *m,sfRenderWindow* pwindow, Point *pview_center, float scale) {
    if (m == NULL || pwindow == NULL) return;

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
                sfVector2f position = {((m->blocks[i][j]->p->x)-(pview_center->x))*(scale),
                                      ((m->blocks[i][j]->p->y)-(pview_center->y))*(scale)};
                sfSprite_setPosition(m->blocks[i][j]->sprite,position);
                float sprite_scale=(BLOCK_SIZE*scale)/((float)32);
                sfVector2f scle={sprite_scale,sprite_scale};
                sfSprite_setScale(m->blocks[i][j]->sprite, scle);
                sfRenderWindow_drawSprite(pwindow, m->blocks[i][j]->sprite, NULL);
                render_hitbox(m->blocks[i][j]->h, pwindow, position, scale);
            }
        }
    }
	// Cleanup (destroy sprite and texture to avoid leaks), should be done later at the end
}


/**
 * @brief
 * Renders hitbox
 * \position position (uppper left corner) of the sprite (in pixels)
 */
void render_hitbox(Hitbox* hit, sfRenderWindow* pwindow, sfVector2f position, float factor){
    if (hit!=NULL && pwindow!=NULL){
        sfRectangleShape *box = sfRectangleShape_create();

        sfRectangleShape_setPosition(box, position);// upper left corner
        sfRectangleShape_setSize(box, (sfVector2f){hit->width*factor, hit->height*factor});
        sfRectangleShape_setOutlineColor(box, sfGreen);
        sfRectangleShape_setOutlineThickness(box, 1);
        sfRectangleShape_setFillColor(box, sfColor_fromRGBA(255, 0, 0,0));
        sfRenderWindow_drawRectangleShape(pwindow, box, NULL);

        sfRectangleShape_destroy(box);
    }
}
