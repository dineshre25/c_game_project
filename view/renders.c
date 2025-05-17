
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

void render_animation(Animation* panimation, sfRenderWindow* pwindow, sfVector2f position, sfTexture* ptexture, sfSprite* psprite, float factor) {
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
        set_Position_Sprite(psprite, (sfVector2f){position.x, position.y});

        //Set scale
        sfSprite_setScale(psprite,(sfVector2f){panimation->scale*factor, panimation->scale*factor});
		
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
void render_animation_group(AnimationGroup* panimation_group, sfRenderWindow* pwindow, sfVector2f position, float factor) {
    if (panimation_group!=NULL && pwindow!=NULL){
        render_animation(get_active(panimation_group), pwindow, position, panimation_group->ptexture, panimation_group->psprite, factor);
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

void render_character(Character* pcharacter, sfRenderWindow* pwindow, sfVector2f position, float factor) {
    if (pcharacter!=NULL && pwindow!=NULL){
        render_animation_group(pcharacter->panimation_group, pwindow, position, factor);
        render_hitbox(pcharacter->phit_box, pwindow, position, factor);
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
	static sfVector2u last_size = {0, 0}; // Static variable to store the last size
    sfVector2u current_size = sfRenderWindow_getSize(c->pwindow);
     if (current_size.x != last_size.x || current_size.y != last_size.y){
        set_pixel_scale(m, c);
        last_size.x = current_size.x;
     	last_size.y = current_size.y;
        update_sprites(m, c);
     }
    // Render the background image
    int i;
	for (i=0;i<m->nb_sprites;i++) {
		sfRenderWindow_drawSprite(c->pwindow, m->sprites[i], NULL);
	}
	// Cleanup (destroy sprite and texture to avoid leaks), should be done later at the end
}


/**
 * @brief
 * Renders hitbox
 * \position (in pixels)
 */
void render_hitbox(Hitbox* hit, sfRenderWindow* pwindow, sfVector2f position, float factor){
    sfRectangleShape *box = sfRectangleShape_create();
    sfRectangleShape_setPosition(box, position);
    sfRectangleShape_setSize(box, (sfVector2f){hit->width*factor, hit->height*factor});
    sfRectangleShape_setOutlineColor(box, sfGreen);
    sfRectangleShape_setOutlineThickness(box, 1);
    sfRenderWindow_drawRectangleShape(pwindow, box, NULL);
    sfRectangleShape_destroy(box);
}
