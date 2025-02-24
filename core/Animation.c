/*
 * Animation.c
 */


#include "Animation.h"


// Constructors/Destructors
/**
 * @brief
 * Creates a new instance of Animation with 
 * default arguments
 */
/*Animation* new_animation(){
	Animation* panimation=(Animation*) malloc(sizeof(Animation));
	
	panimation->filename="";
	panimation->w=64;
	panimation->h=64;
	panimation->start_x=0;
	panimation->start_y=0;
	panimation->nb_sprites=0;
	panimation->id=0;
	panimation->duration=1;
	
	return panimation;
}*/

/**
 * @brief
 * Creates a new instance of Animation given
 * (in order) :
 * the width and heigth of a single frame, the 
 * start_x, start_y, the nb of sprites and 
 * duration of the animation.
 * Ex: ={16, 16, 0, 0, 4, 1} creates a 
 */
Animation* new_animation(char* filename, float data[6]){
	Animation* panimation=(Animation*) malloc(sizeof(Animation));
	
	panimation->filename=filename;
	panimation->w=(unsigned int)data[0];
	panimation->h=(unsigned int)data[1];
	panimation->start_x=(unsigned int)data[2];
	panimation->start_y=(unsigned int)data[3];
	panimation->nb_sprites=(unsigned char)data[4];
	panimation->id=0;
	panimation->duration=data[5];
	
	return panimation;
}

/**
 * @brief
 * Free memory
 */
void free_animation(Animation* panimation){
	free(panimation);
}

/**
 * @brief
 * Creates a copy from another Animation
 */
Animation* copy_animation(Animation* panimation){
	float info[6]={panimation->w, panimation->h, panimation->start_x, panimation->start_y, panimation->nb_sprites, panimation->duration};
	return new_animation(panimation->filename, info);
}


//Getters/Setters
/**
 * @brief
 * Returns the filename/repertory to the source image
 */
char* get_filename(Animation* panimation){
	return panimation->filename;
}

/**
 * @brief
 * Changes the repertory where to find the sprites-sheet
 */
void set_filename(Animation* panimation, char* filename){
	panimation->filename=filename;
}

/**
 * @brief
 * Returns the id of the active frame/sprite
 */
unsigned char get_id(Animation* panimation){
	return panimation->id;
}

/**
 * @brief
 * Changes the active sprite to the required frame position.
 * @param
 * \panimation Pointer to the animation
 * \id New id
 */
void set_id(Animation* panimation, unsigned char id){
	panimation->id=id%panimation->nb_sprites;
}

/**
 * @brief
 * Returns the number of sprites contained in this animation
 */
unsigned char get_nb_sprites(Animation* panimation){
	return panimation->nb_sprites;
}

/**
 * @brief
 * Changes the number of sprites contained in this animation.
 * @param
 * \panimation Pointer to the animation
 * \nb_sprites New nb_sprites
 */
void set_nb_sprites(Animation* panimation, unsigned char nb_sprites){
	panimation->nb_sprites=nb_sprites;
}

/**
 * @brief
 * Returns the duration of the animation
 */
float get_duration(Animation* panimation){
	return panimation->duration;
}

/**
 * @brief
 * Changes the duration of this animation.
 * @param
 * \panimation Pointer to the animation
 * \duration New duration of the animation
 */
void set_duration(Animation* panimation, float duration){
	panimation->duration=duration;
}

/**
 * @brief
 * Returns the width of the sprites
 */
unsigned int get_width(Animation* panimation){
	return panimation->w;
}

/**
 * @brief
 * Changes the width of this animation.
 * @param
 * \panimation Pointer to the animation
 * \width New width of the animation
 */
void set_width(Animation* panimation, unsigned int width){
	panimation->w=width;
}

/**
 * @brief
 * Returns the height of the sprites
 */
unsigned int get_height(Animation* panimation){
	return panimation->h;
}

/**
 * @brief
 * Changes the height of this animation.
 * @param
 * \panimation Pointer to the animation
 * \height New height of the animation
 */
void set_height(Animation* panimation, unsigned int height){
	panimation->h=height;
}

/**
 * @brief
 * Returns the x position where the sprite starts
 */
unsigned int get_start_x(Animation* panimation){
	return panimation->start_x;
}

/**
 * @brief
 * Changes the x-beginning of this animation.
 * @param
 * \panimation Pointer to the animation
 * \start_x New start_x of the animation
 */
void set_start_x(Animation* panimation, unsigned int start_x){
	panimation->start_x=start_x;
}

/**
 * @brief
 * Returns the y position where the sprite starts
 */
unsigned int get_start_y(Animation* panimation){
	return panimation->start_y;
}

/**
 * @brief
 * Changes the y-beginning of this animation.
 * @param
 * \panimation Pointer to the animation
 * \start_y New start_y of the animation
 */
void set_start_y(Animation* panimation, unsigned int start_y){
	panimation->start_y=start_y;
}


// Methods
/**
 * @brief
 * Switches to the next frame.
 */
void next(Animation* panimation){
	if (panimation!=NULL){
		panimation->id=(panimation->id+1)%panimation->nb_sprites;
	}
}

/**
 * @brief
 * Switches to the previous frame.
 */
void previous(Animation* panimation){
	if (panimation!=NULL){
		panimation->id=(panimation->id-1)%panimation->nb_sprites;
	}
}

/**
 * @brief
 * Reset to the first frame.
 */
void first(Animation* panimation){
	if (panimation!=NULL){
		panimation->id=0;
	}
}

/**
 * @brief
 * Reset to the first frame.
 */
void last(Animation* panimation){
	if (panimation!=NULL){
		panimation->id=panimation->nb_sprites-1;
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
