


#include "Animation.h"


// Constructors/Destructors
/**
 * @brief
 * Creates a new instance of Animation with 
 * default arguments
 */
Animation* newAnimation(){
	Animation* panimation=(Animation*) malloc(sizeof(Animation));
	filename="";
	id=0;
	nb_sprites=0;
	duration=1;
	return panimation;
}

/**
 * @brief
 * Creates a new instance of Animation by passing
 * the nb of sprites and duration of the animation
 */
Animation* newAnimation(char* filename, float data[2]){		// Pass the nb of sprites and duration of the animation
	Animation* panimation=(Animation*) malloc(sizeof(Animation));
	panimation->filename=filename;
	id=0;
	nb_sprites=(unsigned char)data[0];
	duration=data[1];
	return panimation;
}

/**
 * l
 */
void freeAnimation(Animation* panimation){
	free(panimation);
}

/**
 * Creates a copy from another Animation
 */
Animation* copyAnimation(Animation* panimation){
	return newAnimation(panimation->filename, {panimation->nb_sprites, panimation->duration});
}


//Getters/Setters
char* getFilename(Animation* panimation){
	return panimation->filename;
}

void setFilename(Animation* panimation, char* filename){
	panimation->filename=filename;
}

unsigned char getId(Animation* panimation){
	return panimation->id;
}

void setId(Animation* panimation, unsigned char id){
	if (id<nb_sprites){
		panimation->id=id;
	}
}

unsigned char getNbSprites(Animation* panimation){
	return panimation->nb_sprites;
}

void setNbSprites(Animation* panimation, unsigned char nb_sprites){
	panimation->nb_sprites=nb_sprites;
}

float getDuration(Animation* panimation){
	return panimation->duration;
}

void setDuration(Animation* panimation, float duration){
	panimation->duration=duration;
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

