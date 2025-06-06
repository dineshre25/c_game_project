/*
 * Animation.c
 */


#include "Animation.h"


// Constructors/Destructors

/**
 * Constructor
 * @brief
 * Creates a new instance of Animation given
 * (in order) :
 * {width, heigth, scale, nb_sprites, duration, start_x, start_y, marginx1, marginx2, marginy1, marginy2}
 * Ex: ={16, 16, 1, 4, 1, 0, 0, 0, 0, 0, 0} creates an animation
 * with 4 frames of size 16x16px, starting at (0, 0)
 * with no offsets in the image sourced, scaled 1, lasting 1 second.
 */
Animation* new_animation(const char* filename, const float data[11]){
	Animation* panimation=(Animation*) malloc(sizeof(Animation));

	memcpy(panimation->filename, filename, MAX_LEN_FILENAME);
	//panimation->filename=filename;
	panimation->w=(unsigned int)data[0];
	panimation->h=(unsigned int)data[1];
	panimation->scale=data[2];
	panimation->nb_sprites=(unsigned char)data[3];
	panimation->id=0;
	// Time
	panimation->duration=data[4];
	panimation->dt=0;
	panimation->start_x=(unsigned int)data[5];
	panimation->start_y=(unsigned int)data[6];
	panimation->marginx1=(unsigned int)data[7];
	panimation->marginx2=(unsigned int)data[8];
	panimation->marginy1=(unsigned int)data[9];
	panimation->marginy2=(unsigned int)data[10];

	panimation->dir=1;
	
	return panimation;
}

/**
 * @brief
 * Free memory
 */
void free_animation(Animation* panimation){
	free(panimation);
}

//Getters/Setters
/**
 * @brief
 * Returns the width of the sprites or 0 if panimation=NULL
 */
unsigned int get_width(Animation* panimation){
	if (panimation!=NULL){
		return panimation->w;
	}
	return 0;
}

/**
 * @brief
 * Returns the height of the sprites or 0 if panimation=NULL
 */
unsigned int get_height(Animation* panimation){
	if (panimation!=NULL){
		return panimation->h;
	}
	return 0;
}

/**
 * @brief
 * Returns the x position where the sprite starts or -1 if panimation=NULL
 */
int get_start_x(Animation* panimation){
	if (panimation!=NULL){
		return panimation->start_x;
	}
	return -1;
}

/**
 * @brief
 * Returns the y position where the sprite starts or -1 if panimation=NULL
 */
int get_start_y(Animation* panimation){
	if (panimation!=NULL){
		return panimation->start_y;
	}
	return -1;
}

/**
 * @brief
 * Returns the number of sprites contained in this animation or 0 if @panimation=NULL.
 */
unsigned char get_nb_sprites(Animation* panimation){
	if (panimation!=NULL){
		return panimation->nb_sprites;
	}
	return 0;
}

/**
 * @brief
 * Returns the delta time spent since the beginning of the animation or -1 if panimation=NULL
 */
double get_dt_animation(Animation* panimation){
	if (panimation!=NULL){
		return panimation->dt;
	}
	return -1;
}

/**
 * @brief
 * Adds to the delta time spent since the beginning of the animation.
 */
void add_dt_animation(Animation* panimation, double dt){
	if (panimation!=NULL){
		//printf("add_dt_animation\n");
		panimation->dt+=dt;
		// Loops
		if (panimation->dt >= panimation->duration){
			panimation->dt=0;
		}
		panimation->id=(char)floor(panimation->dt/panimation->duration*(double)panimation->nb_sprites);
		//printf("panimation->nb_sprites:%d\n", panimation->nb_sprites);
		//printf("panimation->dt:%lf\n", panimation->dt);
		//printf("panimation->duration:%lf\n", panimation->duration);
		//printf("panimation->id:%d\n", panimation->id);
	}else{
		//printf("panimation is NULL\n");
	}
}

// Methods
/**
 * @brief
 * Switches to the next frame.
 */
void next_animation(Animation* panimation){
	if (panimation!=NULL){
		panimation->id=(panimation->id+1)%panimation->nb_sprites;
	}
}

/**
 * @brief
 * Switches to the previous frame.
 */
void previous_animation(Animation* panimation){
	if (panimation!=NULL){
		if (panimation->id>0){
			panimation->id=(panimation->id-1)%panimation->nb_sprites;
		}else{
			panimation->id=panimation->nb_sprites-1;
		}
	}
}

/**
 * @brief
 * Reset to the first frame.
 */
void first_animation(Animation* panimation){
	if (panimation!=NULL){
		panimation->id=0;
	}
}

/**
 * @brief
 * Reset to the first frame.
 */
void last_animation(Animation* panimation){
	if (panimation!=NULL){
		panimation->id=panimation->nb_sprites-1;
	}
}



// Debug
void toConsole(Animation* panimation){
	printf("\n*Animation\n");
	printf(" - w: %u ; h: %u\n", panimation->w, panimation->h);
	printf(" - start_x: %u ; start_y: %u\n", panimation->start_x, panimation->start_y);
	printf(" - marginx1: %u ; marginx2: %u ; marginy1: %u ; marginy2: %u\n", panimation->marginx1, panimation->marginx2, panimation->marginy1, panimation->marginy2);
	printf(" - id_active: %d\n", panimation->id);
	printf(" - dt: %f\n", panimation->dt);

}


