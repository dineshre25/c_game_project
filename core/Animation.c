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
 * the width and heigth of a single frame, the 
 * start_x, start_y, offsetx1, offsetx2, offsety1,
 * offsety2, the scale, the nb of sprites and
 * duration of the animation.
 * Ex: ={16, 16, 0, 0, 0, 0, 0, 0, 1, 4, 1} creates an animation
 * with 4 frames of size 16x16px, starting at (0, 0)
 * with no offsets in the image sourced, scaled 1, lasting 1 second.
 *
 * Offsets:
 * ###################
 * #       y1        #
 * #    ########     #
 * #    #      #     #
 * # x1 #      # x2  #
 * #    ########     #
 * #     y2          #
 * ###################
 */
Animation* new_animation(const char* filename, const float data[11]){
	Animation* panimation=(Animation*) malloc(sizeof(Animation));

	memcpy(panimation->filename, filename, MAX_LEN_FILENAME);
	//panimation->filename=filename;
	panimation->w=(unsigned int)data[0];
	panimation->h=(unsigned int)data[1];
	panimation->start_x=(unsigned int)data[2];
	panimation->start_y=(unsigned int)data[3];
	panimation->offsetx1=(unsigned int)data[4];
	panimation->offsetx2=(unsigned int)data[5];
	panimation->offsety1=(unsigned int)data[6];
	panimation->offsety2=(unsigned int)data[7];
	panimation->scale=data[8];
	panimation->nb_sprites=(unsigned char)data[9];
	panimation->id=0;
	
	// Time
	panimation->dt=0;
	panimation->duration=data[10];
	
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
	float info[7]={panimation->w, panimation->h, panimation->start_x, panimation->start_y, panimation->scale, panimation->nb_sprites, panimation->duration};
	return new_animation(panimation->filename, info);
}





//Getters/Setters
/**
 * @brief
 * Returns the filename/repertory to the source image
 */
char* get_filename_animation(Animation* panimation){
	return panimation->filename;
}

/**
 * @brief
 * Changes the repertory where to find the sprites-sheet
 */
void set_filename_animation(Animation* panimation, char* filename){
	if (panimation!=NULL){
		memcpy(panimation->filename, filename, MAX_LEN_FILENAME);
	}
}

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
 * Changes the width of this animation.
 * @param
 * \panimation Pointer to the animation
 * \width New width of the animation
 */
void set_width(Animation* panimation, unsigned int width){
	if (panimation!=NULL){
		panimation->w=width;
	}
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
 * Changes the height of this animation.
 * @param
 * \panimation Pointer to the animation
 * \height New height of the animation
 */
void set_height(Animation* panimation, unsigned int height){
	if (panimation!=NULL){
		panimation->h=height;
	}
}

/**
 * @brief
 * Returns the x position where the sprite starts or -1 if panimation=NULL
 */
unsigned int get_start_x(Animation* panimation){
	if (panimation!=NULL){
		return panimation->start_x;
	}
	return -1;
}

/**
 * @brief
 * Changes the x-beginning of this animation.
 * @param
 * \panimation Pointer to the animation
 * \start_x New start_x of the animation
 */
void set_start_x(Animation* panimation, unsigned int start_x){
	if (panimation!=NULL){
		panimation->start_x=start_x;
	}
}

/**
 * @brief
 * Returns the y position where the sprite starts or -1 if panimation=NULL
 */
unsigned int get_start_y(Animation* panimation){
	if (panimation!=NULL){
		return panimation->start_y;
	}
	return -1;
}

/**
 * @brief
 * Changes the y-beginning of this animation.
 * @param
 * \panimation Pointer to the animation
 * \start_y New start_y of the animation
 */
void set_start_y(Animation* panimation, unsigned int start_y){
	if (panimation!=NULL){
		panimation->start_y=start_y;
	}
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
 * Changes the number of sprites contained in this animation.
 * @param
 * \panimation Pointer to the animation
 * \nb_sprites New nb_sprites
 */
void set_nb_sprites(Animation* panimation, unsigned char nb_sprites){
	if (panimation!=NULL){
		panimation->nb_sprites=nb_sprites;
	}
}

/**
 * @brief
 * Returns the scale of this animation.
 * @param
 * \panimation Pointer to the animation
 * @return
 * scale or -1 if panimation=NULL
 */
float get_scale(Animation* panimation){
	if (panimation!=NULL){
		return panimation->scale;
	}
	return -1;
}

/**
 * @brief
 * Changes the y-beginning of this animation.
 * @param
 * \panimation Pointer to the animation
 * \start_y New start_y of the animation
 */
void set_scale(Animation* panimation, float scale){
	if (panimation!=NULL){
		panimation->scale=scale;
	}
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
	if (panimation!=NULL){
		panimation->id=id%panimation->nb_sprites;
	}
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
		printf("add_dt_animation\n");
		panimation->dt+=dt;
		// Loops
		if (panimation->dt >= panimation->duration){
			panimation->dt=0;
		}
		panimation->id=(char)floor(panimation->dt/panimation->duration*(double)panimation->nb_sprites);
		printf("panimation->nb_sprites:%d\n", panimation->nb_sprites);
		printf("panimation->dt:%lf\n", panimation->dt);
		printf("panimation->duration:%lf\n", panimation->duration);
		printf("panimation->id:%d\n", panimation->id);
	}else{
		printf("panimation is NULL\n");
	}
}

/**
 * @brief
 * Returns the duration of the animation or -1 if @panimation=NULL
 */
double get_duration(Animation* panimation){
	if (panimation!=NULL){
		return panimation->duration;
	}
	return -1;
}

/**
 * @brief
 * Changes the duration of this animation.
 * @param
 * \panimation Pointer to the animation
 * \duration New duration of the animation
 */
void set_duration(Animation* panimation, double duration){
	if (panimation!=NULL){
		panimation->duration=duration;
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

