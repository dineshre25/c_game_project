
#include "renders.h"
#include "../core/Game_info.h"
#include "../core/Map.h"

/**
 * @brief
 * Renders an Animation at a position in the window
 * @[in]
 * \panimation: animation to be rendered
 * \pwindow: window to be rendered
 * \position: where to be rendered on the screen
 */

void render_animation(Animation* panimation, sfRenderWindow* pwindow, Point position, sfTexture* ptexture, sfSprite* psprite) {
    if (panimation!=NULL && pwindow!=NULL){
        // Creates Texture and Sprites if NULL
        int flag=0;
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


        set_Position_Sprite(psprite, (sfVector2f){position.x, position.y});

        //Set scale
        sfSprite_setScale(psprite,(sfVector2f){panimation->scale, panimation->scale});
		sfSprite_setScale(psprite, mscale);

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
 * Renders an AnimationGroup at a position in the window
 */

void render_animation_group(AnimationGroup* panimation_group, sfRenderWindow* pwindow, Point position) {
    if (panimation_group!=NULL && pwindow!=NULL){
        render_animation(get_active(panimation_group), pwindow, position, panimation_group->ptexture, panimation_group->psprite);
    }
}

/**
 * @brief Renders the character at a position in the window.
 * @param[in] : Point \p position to be rendered
 * TODO
 */

void render_characters(Character* pcharacter, sfRenderWindow* pwindow, Point position) {
    if (pcharacter!=NULL && pwindow!=NULL){
        render_animation_group(pcharacter->panimation_group, pwindow, position);
    }
}

/**
 * @brief Renders the character at a position in the window.
 * @param[in] : Point \p position to be rendered
 */

void render_character(Character* pcharacter, sfRenderWindow* pwindow, Point position) {
    if (pcharacter!=NULL && pwindow!=NULL){
        render_animation_group(pcharacter->panimation_group, pwindow, position);
    }
}



/**
 * @brief
 * Render an animation to the screen.
 * @[in]
 * \panimation: animation to be rendered
 * \p: where to be rendered on the screen
 * \pwindow: window to be rendered
 */
/*void render_to_window(Animation* panimation, sfVector2f pos, sfRenderWindow* pwindow){
	if (panimation!=NULL){
		// Position of the frame selected in the image.
		sfIntRect rect = {panimation->start_x,
			panimation->start_y,
			panimation->start_x+panimation->w,
			panimation->start_y+panimation->h};

		// Creates a texture
		sfTexture* texture = sfTexture_createFromFile(panimation->filename, &rect);

		// Creates a new sprite.
		sfSprite* sprite = sfSprite_create();
		sfSprite_setPosition(sprite, pos);		// Move sprite to the desired pos.
		sfSprite_setTexture(sprite, texture, sfTrue);

        // Render the sprite
        sfRenderWindow_drawSprite(pwindow, sprite, NULL);
	}
}*/

/**
 * @brief
 * Renders the map block by block stored in the sprites array in map
 * @param[in] : /Map to be rendered and the window: Map *m, window *p
 */
void render_map(Map *m, sfRenderWindow* window) {
	static sfVector2u last_size = {0, 0}; // Static variable to store the last size
    sfVector2u current_size = sfRenderWindow_getSize(window);
     if (current_size.x != last_size.x || current_size.y != last_size.y){
        set_pixel_scale(m, window);
        last_size.x = current_size.x;
     	last_size.y = current_size.y;
        update_sprites(m);
     }
    // Render the background image            
    int i;
	for (i=0;i<m->nb_sprites;i++) {
		sfRenderWindow_drawSprite(window, m->sprites[i], NULL);
	}
	// Cleanup (destroy sprite and texture to avoid leaks), should be done later at the end
}


/**
 * @brief
 * Renders hitbox
 */
void render_hitbox(sfRenderWindow* pwindow, Hitbox* hit){
    sfRectangleShape *box = sfRectangleShape_create();
    sfRectangleShape_setPosition(box,(sfVector2f){hit->point->x, hit->point->y});
    sfRectangleShape_setSize(box, (sfVector2f){hit->width, hit->height});
    sfRectangleShape_setOutlineColor(box, sfGreen);
    sfRectangleShape_setOutlineThickness(box, 1);
    sfRenderWindow_drawRectangleShape(pwindow, box, NULL);
    sfRectangleShape_destroy(box);
}
