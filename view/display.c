
#include <stdio.h>
#include <stdlib.h>
#include <SFML/Graphics.h>
#include <math.h>
#include "../core/Map.h"

//#include "display.h"

/*
 * Window
 */

/**
* @brief Create and dimension a window before to return it
*
* @param title Name of the window created
* @param width Number pixels of the window's width created 
* @param height Number pixels of the window's height created
*
* @return Window created or NULL if the malloc fails
*/
sfRenderWindow * create_Window(char *title, int width, int height){
    sfRenderWindow *window = NULL;
    sfVideoMode mode = {width, height, 32};
    window= sfRenderWindow_create(mode,title,sfDefaultStyle | sfClose,NULL);
    if(window==NULL){
        fprintf(stderr,"Error : Could not create window\n");
        return NULL;
    }
    return window;
}

/**
* @brief Display the window with a background's color
*
* @param window Window displayed
* @param color Color of background
*/
void display_Window(sfRenderWindow * window, sfColor color){
    sfRenderWindow_clear(window, color);
    sfRenderWindow_display(window);
}

/**
* @brief Get the size of the window
*
* @param window Window whose the size is returned
*
* @return Size of the window in a sfVector2u
*/
sfVector2u get_sizeWindow(sfRenderWindow * window){
	return sfRenderWindow_getSize(window);
}

/**
* @brief Display the size of the window
*
* @param window Window whose the size is displayed
*/
void display_sizeWindow(sfRenderWindow * window){
	printf("\n");
	printf("Width of the window : %d\n", get_sizeWindow(window).x);
	printf("Heigth of the window : %d\n", get_sizeWindow(window).y);
	printf("\n");
}

/**
* @brief Free the allocated memory of the window
*
* @param window Window with an allocated memory
*/
void destroy_Window(sfRenderWindow *window){
	sfRenderWindow_destroy(window);
}



/*
 * Texture
 */

/**
* @brief Create a texture from a image
*
* @param name Name of the image (.png)
*
* @return Texture created or NULL if the creation fails
*/
sfTexture *create_Texture(char *name){
    sfTexture *texture=sfTexture_createFromFile(name,NULL);
    if(texture==NULL) {
        fprintf(stderr,"Error : Could not create texture with %s\n",name);
        return NULL;
    }
    return texture;
}

/**
* @brief Get the size of the texture
*
* @param texture Texture whose the size is returned
*
* @return Size of the texture in a sfVector2u
*/
sfVector2u get_sizeTexture(const sfTexture * texture){
	return sfTexture_getSize(texture);
}

/**
* @brief Set the size of the sprite in fullscreen
*
* @param window Window whose the size is token like references
* @param sprite Sprite whose the size is set in fullscreen
* @param rect IntRect of the sprite if there is one or NULL else
*/
void set_SpriteFullscreen(sfRenderWindow * window, sfSprite *sprite){
	float sizeWindowX = get_sizeWindow(window).x;
	float sizeWindowY= get_sizeWindow(window).y;
	
	sfVector2f vectScale= sfSprite_getScale(sprite);
	sfVector2u vectRect=get_sizeIntRect(sprite);  

	float coeffX = (sizeWindowX/vectRect.x)*vectScale.x;
	float coeffY = (sizeWindowY/vectRect.y)*vectScale.y; 
	 sfSprite_setScale(sprite,(sfVector2f){coeffX,coeffY});
}

/**
* @brief Free the allocated memory of the texture
*
* @param texture Texture with an allocated memory
*/
void destroy_Texture(sfTexture *texture){
	sfTexture_destroy(texture);
}

/**
* @brief Free the allocated memory of the tab of textures
*
* @param texture Tab with an allocated memory for it and for all its textures
* @param nb_Texture Number of textures in the tab
*/
void destroy_TabTexture(sfTexture **texture, int nb_Texture){
  for(int i=0; i<nb_Texture;i++){
          destroy_Texture(texture[i]);
        }
  free(texture);
}


/*
 * Sprite
 */

/**
* @brief Create and set a sprite from a texture
*
* @param texture Texture for the setting of the sprite
*
* @return Sprite created or NULL if the creation fails
*/
sfSprite *create_Sprite(sfTexture *texture){
	sfSprite *sprite=sfSprite_create();
	if(sprite==NULL){
		fprintf(stderr,"Error : Could not create sprite\n");
		return NULL;
	}
	sfSprite_setTexture(sprite,texture,sfTrue);
	return sprite;
}

/**
* @brief Display the window with a sprite and a background's color
*
* @param sprite Sprite drew on the window
* @param window Window displayed
* @param color Color of background
*/
void display_Sprite(const sfSprite *sprite, sfRenderWindow *window, sfColor color){
	sfRenderWindow_clear(window, color);
	sfRenderWindow_drawSprite(window,sprite,NULL);
	sfRenderWindow_display(window);
}

/**
* @brief Display the window with two sprites and a background's color
*
* @param sprite First sprite drew on the window
* @param sprite2 Second sprite drew on the window
* @param window Window displayed
* @param color Color of background
*/
void display_Sprite2(const sfSprite *sprite,const sfSprite *sprite2, sfRenderWindow *window, sfColor color){
    sfRenderWindow_clear(window, color);
    sfRenderWindow_drawSprite(window,sprite,NULL);
    sfRenderWindow_drawSprite(window,sprite2,NULL);
    sfRenderWindow_display(window);
}

/**
* @brief Display the window with three sprites and a background's color
*
* @param sprite First sprite drew on the window
* @param sprite2 Second sprite drew on the window
* @param sprite3 Third sprite drew on the window
* @param window Window displayed
* @param color Color of background
*/
void display_Sprite3(const sfSprite *sprite,const sfSprite *sprite2,const sfSprite *sprite3, sfRenderWindow *window, sfColor color){
    sfRenderWindow_clear(window, color);
    sfRenderWindow_drawSprite(window,sprite,NULL);
    sfRenderWindow_drawSprite(window,sprite2,NULL);
    sfRenderWindow_drawSprite(window,sprite3,NULL);
    sfRenderWindow_display(window);
}

/**
* @brief Display the window with the menu and its levels
*
* @param menu Menu displayed on the window
* @param window Window displayed
* @param color Color of background
*/
void display_cases^(const Menu *menu, sfRenderWindow *window, sfColor color){
    sfRenderWindow_clear(window, color);
    sfRenderWindow_drawSprite(window,menu->backg->spt,NULL);
    for(int i=0;i<*(menu->nbtabCase);i++){
      sfRenderWindow_drawSprite(window,menu->tabCase[i]->spt,NULL);
    }
    sfRenderWindow_drawSprite(window,menu->btnHome->spt,NULL);
    sfRenderWindow_display(window);
}

/**
* @brief Display the window with a sprite without clear before
*
* @param sprite Sprite drew on the window
* @param window Window displayed
*/
void display_Spritenoclear(const sfSprite *sprite, sfRenderWindow *window){
  sfRenderWindow_drawSprite(window,sprite,NULL);
  sfRenderWindow_display(window);
}

/**
* @brief Display the size of the sprite
*
* @param sprite Sprite whose the size is displayed
*/
void display_sizeSprite(sfSprite * sprite){
	printf("\n");
	printf("Width of the sprite : %f\n", get_sizeSprite(sprite).x);
	printf("Heigth of the sprite : %f\n", get_sizeSprite(sprite).y);
	printf("\n");
}

/**
* @brief Free the allocated memory of the sprite
*
* @param sprite Sprite with an allocated memory
*/
void destroy_Sprite(sfSprite *sprite){
	sfSprite_destroy(sprite);
}

/**
* @brief Free the allocated memory of the tab of sprites
*
* @param sprite Tab with an allocated memory for it and for all its sprites
* @param nb_Sprite Number of sprites in the tab
*/
void destroy_TabSprite(sfSprite **sprite, int nb_Sprite){
  for(int i=0; i<nb_Sprite;i++){
          destroy_Sprite(sprite[i]);
        }
  free(sprite);
}


/**
* @brief Get the size of the sprite
*
* @param sprite Sprite whose the size is returned
*
* @return Size of the sprite in a sfVector2f
*/
sfVector2f get_sizeSprite(const sfSprite * sprite){
	sfVector2f vect;
	sfVector2f vectScale = sfSprite_getScale(sprite);
	vect.x=get_sizeTexture(sfSprite_getTexture(sprite)).x*vectScale.x;
	vect.y=get_sizeTexture(sfSprite_getTexture(sprite)).y*vectScale.y;
	return vect;
}

/**
* @brief Set the position of the sprite without display it
*
* @param window Window whose the size is token like references
* @param sprite Sprite whose the position will be set on the center
*/
void center_Sprite(sfRenderWindow *window, sfSprite *sprite){ // Pas sur du bon fonctionement (negatif)
        sfVector2f vectScale= sfSprite_getScale(sprite);
	if(vectScale.x==0 && vectScale.y==0){
	  float x = (get_sizeWindow(window).x/2)-get_sizeSprite(sprite).x/2;
	  float y = (get_sizeWindow(window).y/2)-get_sizeSprite(sprite).y/2;
	  set_Position_Sprite(sprite, (sfVector2f){x,y});
	}else{
	  float x = (get_sizeWindow(window).x/2)-(get_sizeSprite(sprite).x/2)*vectScale.x;
	  float y = (get_sizeWindow(window).y/2)-(get_sizeSprite(sprite).y/2)*vectScale.y;
	  set_Position_Sprite(sprite, (sfVector2f){x,y});
	}
}


/**
* @brief Set the position of the sprite without display it
*
* @param sprite Sprite whose the position will be set
* @param vector Vector two dimension which replace the position of the sprite
*/
void set_Position_Sprite(sfSprite *sprite, sfVector2f vector){
    sfSprite_setPosition(sprite,vector);
}

/**
* @@brief Move the sprite changing its position without display it
*
* @param sprite Sprite whose the position will be changed
* @param vector Offset two dimension which is added with the position of the sprite
*/
void move_Position_Sprite(sfSprite *sprite, sfVector2f vector){     // A sup car collision ?
	int diffx=get_Position_Sprite(sprite).x-vector.x;
	int diffy=get_Position_Sprite(sprite).y-vector.y;
	int diffendx=1150-(get_Position_Sprite(sprite).x+vector.x);
	int diffendy=635-(get_Position_Sprite(sprite).y+vector.y);
	if (vector.x>=0 && vector.y>=0) {
		if (diffendx<0 && diffendy<0) {
		sfSprite_move(sprite,(sfVector2f){vector.x+diffendx,vector.y+diffendy});
		}
		else if (diffendx>=0 && diffendy<0) {
			sfSprite_move(sprite,(sfVector2f){vector.x,vector.y+diffendy});
		}else if (diffendx<0 && diffendy>=0) {
			sfSprite_move(sprite,(sfVector2f){vector.x+diffendx,vector.y});
		}else {
			sfSprite_move(sprite,(sfVector2f){vector.x,vector.y});
		}
	}else if (vector.x<0 && vector.y<0) {
		if (diffx<0 && diffy<0) {
			sfSprite_move(sprite,(sfVector2f){vector.x-diffx+75,vector.y-diffy+40});
		}else if (diffx>=0 && diffy<0) {
			sfSprite_move(sprite,(sfVector2f){vector.x,vector.y-diffy+40});
		}else if (diffx<0 && diffy>=0) {
			sfSprite_move(sprite,(sfVector2f){vector.x-diffx+75,vector.y});
		}else {
			sfSprite_move(sprite,(sfVector2f){vector.x,vector.y});
		}
	}else if (vector.x>=0 && vector.y<0) {
		if (diffendx<0 && diffy<0) {
			sfSprite_move(sprite,(sfVector2f){vector.x+diffendx,vector.y-diffy+40});
		}else if (diffendx<0 && diffy>=0) {
			sfSprite_move(sprite,(sfVector2f){vector.x+diffendx,vector.y});
		}else if (diffendx>=0 && diffy<0) {
			sfSprite_move(sprite,(sfVector2f){vector.x,vector.y-diffy+40});
		}else {
			sfSprite_move(sprite,(sfVector2f){vector.x,vector.y});
		}
	}else {
		if (diffx<0 && diffendy<0) {
			sfSprite_move(sprite,(sfVector2f){vector.x-diffx+75,vector.y+diffendy});
		}else if (diffx<0 && diffendy>=0) {
			sfSprite_move(sprite,(sfVector2f){vector.x-diffx+75,vector.y});
		}else if (diffx>=0 && diffendy<0) {
			sfSprite_move(sprite,(sfVector2f){vector.x,vector.y+diffendy});
		}else {
			sfSprite_move(sprite,(sfVector2f){vector.x,vector.y});
		}
	}

	if (diffx<0 || diffy<0) {
		if (diffx<0) {
			sfSprite_move(sprite,(sfVector2f){});
		}
	}
	sfSprite_move(sprite,vector);
}

/**
* @brief Verify if the mouse clic is in the hitbox of the sprite
*
* @param vect Position of the mouse at the left clic
* @param sprite Sprite whose the hitbox is determined
*
* @return 1 if the left clic is in the sprite hitbox or O else
*/
int inHitbox_Sprite(sfSprite * sprite, sfVector2f vect){
	int xMin = get_Position_Sprite(sprite).x;
	int xMax = xMin+get_sizeIntRect(sprite).x*sfSprite_getScale(sprite).x;
	int yMin = get_Position_Sprite(sprite).y;
	int yMax = yMin+get_sizeIntRect(sprite).y*sfSprite_getScale(sprite).y;
	if(vect.x>=xMin && vect.x<=xMax && vect.y>=yMin && vect.y<=yMax){
		return 1;
	}else{
		return 0;
	}
}

/**
* @brief Verify if the sprite has an IntRect for his size
*
* @param sprite Sprite whose the IntRect is analysed
*
* @return 1 if the sprite has an IntRect or O else (if IntRect size equal Texture size)
*/
int has_IntRect(sfSprite *sprite){
	sfVector2u vectRect=get_sizeIntRect(sprite);
	sfVector2u vectTex=get_sizeTexture(sfSprite_getTexture(sprite));
	if(vectRect.x==vectTex.x && vectRect.y==vectTex.y){
		return 0;
	}else {
		return 1;
	}
}

/**
* @brief Get the position of the sprite
*
* @param sprite Sprite whose the position is returned
*
* @return Position of the sprite
*/
sfVector2f get_Position_Sprite(const sfSprite *sprite){
	return sfSprite_getPosition(sprite);
}

/**
* @brief Set the position and the dimension of the IntRect
*
* @param rectangle IntRect which will be modified
* @param posInImage Position of the IntRect on an image
* @param width Width of the IntRect
* @param height Height of the IntRect
*
* @return
*/
void set_IntRectangle(sfIntRect *rectangle, sfVector2f posInImage, int width, int height){
	if(rectangle==NULL){
		printf("Warning set_IntRectangle: rectangle NULL\n");
	}else{
		rectangle->left = posInImage.x;
		rectangle->top = posInImage.y;
		rectangle->width = width;
		rectangle->height = height;
	}
}

/**
* @brief Create and set an IntRect which represent a part of an image
*
* @param posInImage Position of the IntRect on an image
* @param width Width of the IntRect
* @param height Height of the IntRect
*
* @return IntRect created and set or NULL if the creation fails
*/
sfIntRect *create_IntRectangle(sfVector2f posInImage, int width, int height){
	sfIntRect *rectangle = (sfIntRect*)malloc(sizeof(sfIntRect));
	if(rectangle==NULL){
		fprintf(stderr,"Error : Could not allocatede memory to rectangle\n");
		return NULL;
	}
	set_IntRectangle(rectangle, posInImage, width, height);
	return rectangle;
}

/**
* @brief Get the size of the IntRect
*
* @param rect IntRect whose the size is returned
*
* @return Size of the IntRect in a sfVector2u
*/
sfVector2u get_sizeIntRect(const sfSprite *sprite){
	sfVector2u vectRect=(sfVector2u){sfSprite_getTextureRect(sprite).width,sfSprite_getTextureRect(sprite).height};
	return vectRect;
}

/**
* @brief Set the texture of the sprite with an IntRect
*
* @param rectangle IntRect which modified the texture of the sprite
* @param sprite Sprite which will be set
*/
void set_IntRectangle_To_Sprite(const sfIntRect *rectangle, sfSprite *sprite){
	if(rectangle==NULL){
		printf("Warning set_IntRectangle_To_Sprite: rectangle NULL\n");
	}else{
		sfSprite_setTextureRect(sprite,*rectangle);
	}
}

/**
* @brief Set an IntRect, then set the texture of the sprite
*
* @param rectangle IntRect which will be modified
* @param posInImage Position of the IntRect on an image
* @param width Width of the IntRect
* @param height Height of the IntRect
* @param sprite Sprite which will be set
*/
void set_IntRectangle_And_Sprite(sfIntRect *rectangle, sfVector2f posInImage, int width, int height, sfSprite *sprite){
	if(rectangle==NULL){
		printf("Warning set_IntRectangle_And_Sprite: rectangle NULL\n");
	}else{
		set_IntRectangle(rectangle, posInImage, width, height);
		set_IntRectangle_To_Sprite(rectangle, sprite);
	}
}

/**
* @brief Free the allocated memory of the IntRectangle
*
* @param rect IntRectangle with an allocated memory
*/
void destroy_IntRectangle(sfIntRect *rect){
	free(rect);
}

/**
* @brief Mirror horizontally the sprite
*
* @param sprite Sprite which will be reversed
*/
void reverse_Sprite(sfSprite *sprite){
	sfSprite_setScale(sprite,(sfVector2f){-1,1});
}


/**
* @brief Reverse the sprite at its initial sens
*
* @param sprite Sprite which will be reversed
*/
void normal_Sprite(sfSprite *sprite){
    sfSprite_setScale(sprite,(sfVector2f){1,1});
}

/**
* @brief Display the sprite and display hitbox values thanks to the left clic of the mousse
*
* @param window Window where the sprite is displayed
* @param sprite Sprite which is display
*/
void test_hitbox(sfRenderWindow *window, sfSprite *sprite){
	set_Position_Sprite(sprite,(sfVector2f){0,0});
	display_Sprite(sprite,window,sfBlack);
	while(sfRenderWindow_isOpen(window)){
		sfEvent event;
		while(sfRenderWindow_pollEvent(window, &event)){
			if(event.type==sfEvtClosed || event.key.code==sfKeyEscape){
				sfRenderWindow_close(window);
			}
			if(event.mouseButton.button==sfMouseLeft){
				printf("\n");
				printf("Position X Mousse : %d\n",event.mouseButton.x);
				printf("Position Y Mousse : %d\n",event.mouseButton.y);
				printf("\n");
			}
		}
	}
}

/**
* @brief Display the background and display mouse coordinates
*
* @param window Window where the background would be displayed
* @param sprite Sprite of the background which would be displayed
*/
void test_positionBackg(sfRenderWindow *window, sfSprite *sprite){
  display_Sprite(sprite,window,sfBlack);
  while(sfRenderWindow_isOpen(window)){
	  sfEvent event;
	  while(sfRenderWindow_pollEvent(window, &event)){
		  if(event.type==sfEvtClosed || event.key.code==sfKeyEscape){
			  sfRenderWindow_close(window);
		  }
		  if(event.mouseButton.button==sfMouseLeft){
			  printf("\n");
			  printf("Position X Mousse : %d\n",event.mouseButton.x);
			  printf("Position Y Mousse : %d\n",event.mouseButton.y);
			  printf("\n");
		  }
	  }
  }
}

// Characters and animations
/**
 * @brief
 * Renders an Animation at a position in the window
 * @[in]
 * \panimation: animation to be rendered
 * \pwindow: window to be rendered
 * \position: where to be rendered on the screen
 */

void render_animation(Animation* panimation, sfRenderWindow* pwindow, Point position) {
    if (panimation!=NULL && pwindow!=NULL){
        sfTexture* ptexture=create_Texture(panimation->filename);
        sfSprite* psprite=create_Sprite(ptexture);

        // Choice of the frame in sprite sheet
        sfIntRect *rect_frame=create_IntRectangle((sfVector2f){get_start_x(panimation), get_start_y(panimation)},get_width(panimation),get_height(panimation));
        set_IntRectangle_To_Sprite(rect_frame,psprite);
        set_Position_Sprite(psprite, (sfVector2f){position.x,position.y});

        //Set scale
        sfSprite_setScale(psprite,(sfVector2f){panimation->scale,panimation->scale});
    }else{
        fprintf(stderr, "render_animation: NULL pointer (panimation or pwindow)\n");
    }
}



/**
 * Renders an AnimationGroup at a position in the window
 */

void render_animation_group(AnimationGroup* panimation_group, sfRenderWindow* pwindow, Point position) {
    if (panimation_group!=NULL && pwindow!=NULL){
        render_animation(get_active(panimation_group), pwindow, position);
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
void render_to_window(Animation* panimation, sfVector2f pos, sfRenderWindow* pwindow){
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
}

/**
 * @brief
 * Renders the map block by block stored in the sprites array in map
 * @param[in] : /Map to be rendered and the window: Map *m, window *p
 */
void render_map(Map *m, sfRenderWindow* window) {
	int i;
	for (i=0;i<m->nb_sprites;i++) {
		sfRenderWindow_drawSprite(window, m->sprites[i], NULL);
	}
	// Cleanup (destroy sprite and texture to avoid leaks), should be done later at the end
}


/**
 * @brief Add the texture in the tab
 *
 * @param tab Tab which stocks texture pointer
 * @param texture Texture pointer which is stocked
 * @param nbTab Number of textures pointer in the tab
 *
 * @return nbTab update
 */
#define NB_MAX_TAB 255 // TODO move to somewhere else
int add_TabT(sfTexture **tab, sfTexture *texture, int nbTab){
  if(nbTab<NB_MAX_TAB){
    tab[nbTab]=texture;
    nbTab++;
    return nbTab;
  }else{
    fprintf(stderr,"Could not add a texture\n");
    return 0;
  }
}

/**
* @brief Add the sprite in the tab
*
* @param tab Tab which stocks sprite pointer
* @param sprite Sprite pointer which is stocked
* @param nbTab Number of sprite pointer in the tab
*
* @return nbTab update
*/
int add_TabS(sfSprite **tab, sfSprite *sprite, int nbTab){
  if(nbTab<NB_MAX_TAB){
    tab[nbTab]=sprite;
    nbTab++;
    return nbTab;
  }else{
    fprintf(stderr,"Could not add a sprite\n");
    return 0;
  }
}

/**
* @brief Add the IntRect in the tab
*
* @param tab Tab which stocks IntRect pointer
* @param rect IntRect pointer which is stocked
* @param nbTab Number of IntRect pointer in the tab
*
* @return nbTab update
*/
int add_TabR(sfIntRect **tab, sfIntRect *rect, int nbTab){
  if(nbTab<NB_MAX_TAB){
    tab[nbTab]=rect;
    nbTab++;
    return nbTab;
  }else{
    fprintf(stderr,"Could not add a IntRect\n");
    return 0;
  }
}

/**
* @brief Free the allocated memory of all the texture of the tab
*
* @param tab Tab of texture pointer
* @param nbTab Number of texture pointer in the tab
*/
void destroy_TabT(sfTexture **tab, int nbTab){
  int i;
  for(i=0;i<nbTab;i++){
    destroy_Texture(tab[i]);
  }
}

/**
* @brief Free the allocated memory of all the sprite of the tab
*
* @param tab Tab of sprite pointer
* @param nbTab Number of sprite pointer in the tab
*/
void destroy_TabS(sfSprite **tab, int nbTab){
  int i;
  for(i=0;i<nbTab;i++){
    destroy_Sprite(tab[i]);
  }
}

/**
* @brief Free the allocated memory of all the IntRect of the tab
*
* @param tab Tab of IntRect pointer
* @param nbTab Number of IntRect pointer in the tab
*/
void destroy_TabR(sfIntRect **tab, int nbTab){
  int i;
  for(i=0;i<nbTab;i++){
    destroy_IntRectangle(tab[i]);
  }
}

