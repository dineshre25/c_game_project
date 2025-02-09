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
Animation* new_animation(){
	Animation* panimation=(Animation*) malloc(sizeof(Animation));
	filename="";
	id=0;
	nb_sprites=0;
	duration=1;
	w=64;
	h=64;
	return panimation;
}

/**
 * @brief
 * Creates a new instance of Animation by passing
 * the nb of sprites and duration of the animation
 */
Animation* new_animation(char* filename, float data[4]){		// Pass the w, h and nb of sprites and duration of the animation
	Animation* panimation=(Animation*) malloc(sizeof(Animation));
	panimation->filename=filename;
	id=0;
	nb_sprites=(unsigned char)data[2];
	duration=data[3];
	w=data[0];
	h=datat[1];
	return panimation;
}

/**
 * l
 */
void free_animation(Animation* panimation){
	free(panimation);
}

/**
 * Creates a copy from another Animation
 */
Animation* copy_animation(Animation* panimation){
	return newAnimation(panimation->filename, {ppanimation->w, ppanimation->h, animation->nb_sprites, panimation->duration});
}


//Getters/Setters
char* get_filename(Animation* panimation){
	return panimation->filename;
}

void set_filename(Animation* panimation, char* filename){
	panimation->filename=filename;
}

unsigned char get_id(Animation* panimation){
	return panimation->id;
}

void set_id(Animation* panimation, unsigned char id){
	if (id<nb_sprites){
		panimation->id=id;
	}
}

unsigned char get_nb_sprites(Animation* panimation){
	return panimation->nb_sprites;
}

void set_nb_sprites(Animation* panimation, unsigned char nb_sprites){
	panimation->nb_sprites=nb_sprites;
}

float get_duration(Animation* panimation){
	return panimation->duration;
}

void set_duration(Animation* panimation, float duration){
	panimation->duration=duration;
}

unsigned short get_width(Animation* panimation){
	return panimation->w;
}

void set_width(Animation* panimation, unsigned short width){
	panimation->w=width;
}

unsigned short get_height(Animation* panimation){
	return panimation->h;
}

void set_height(Animation* panimation, unsigned short height){
	panimation->h=height;
}


// Methods
/**
 * @brief
 * Switches to the next frame.
 */
void next(Animation* panimation){
	if (panimation!=NULL){
		panimation->id=(panimation->id+1)%nb_sprites;
	}
}

/**
 * @brief
 * Switches to the previous frame.
 */
void previous(Animation* panimation){
	if (panimation!=NULL){
		panimation->id=(panimation->id-1)%nb_sprites;
	}
}

