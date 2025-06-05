/*
 * AnimationGroup.c
 */

#include "AnimationGroup.h"


// Constructors/Destructors
/**
 * @brief
 * Allocates a new AnimationGroup with the info provided.
 * {
 * 		{w, h, scale, nb_sprites, duration, offsetx, offsety, marginx1, marginx2, marginy1, marginy2},
 * 		...
 * }
 * offsetx is an offset in reference to the left border of the spritesheet
 * offsety is an offset in reference to the precedent line
 * 
 * Exemple: {
 * 		{16, 16, 1, 4, 1, 0, 0, 7, 7, 0, 0}
 * } is a single animation AnimationGroup with no offset (starting in the upper left corner) and margins
 * of 7px on both sides along the x axis and no margins along y axis
 */
AnimationGroup* new_animation_group(const char* filename, const float data[][11], unsigned char nb_animations){
	AnimationGroup* panimation_group=(AnimationGroup*)malloc(sizeof(AnimationGroup));
	
	memcpy(panimation_group->filename, filename, MAX_LEN_FILENAME);

	Animation** panimations=calloc(sizeof(Animation*), nb_animations);// Reserves the memory space for Animation*
	unsigned int y=0;
	for (unsigned char i=0 ; i<nb_animations ; i++){
		y+=data[i][6];		// Adding the y-offset
		// {width, heigth, scale, nb_sprites, duration, start_x, start_y, marginx1, marginx2, marginy1, marginy2}
		float data_an[11]={data[i][0], data[i][1], data[i][2], data[i][3], data[i][4], data[i][5], (float)y, data[i][7], data[i][8], data[i][9], data[i][10]};
		panimations[i]=new_animation(filename, data_an);
		y+=data[i][1];		// Adding the image height for the next animation
	}
    panimation_group->panimations=panimations;

    panimation_group->nb_animations=nb_animations;
    panimation_group->id_active=0;
    panimation_group->dt=0;

	panimation_group->ptexture=create_Texture(panimation_group->filename);
	panimation_group->psprite=create_Sprite(panimation_group->ptexture);
	
	return panimation_group;
}

/*AnimationGroup* copy_animation_group(AnimationGroup* panimation_group) {
	//float data[][7];
	return new_animation_group(panimation_group->filename, );
}*/

void free_animation_group(AnimationGroup* panimation_group){
	if (panimation_group!=NULL){
		for (unsigned char i=0 ; i<panimation_group->nb_animations ; i++){
			free_animation(panimation_group->panimations[i]);
		}
		free(panimation_group->panimations);
		destroy_Texture(panimation_group->ptexture);
		destroy_Sprite(panimation_group->psprite);
		free(panimation_group);
	}
}




//Getters/Setters
/**
 * @brief
 * Returns the repertory where the spritesheet can be found or NULL if @panimation_group=NULL
 */
char* get_filename_animation_group(AnimationGroup* panimation_group){
	if (panimation_group!=NULL){
		return panimation_group->filename;
	}
	return NULL;
}

/**
 * @brief
 * Set the repertory to @filename (where the spritesheet can be found)
 */
void set_filename_animation_group(AnimationGroup* panimation_group, const char* filename){
	if (panimation_group!=NULL){
		memcpy(panimation_group->filename, filename, MAX_LEN_FILENAME);
	}
}

/**
 * @brief
 * Gets a pointer to the active animation (identified by @id_active).
 * @return
 * Returns a pointer to the active animation.
 * NULL if panimation_group was NULL or a problem occured.
 */
Animation* get_active(AnimationGroup* panimation_group){
	if (panimation_group!=NULL){
		return panimation_group->panimations[panimation_group->id_active];
	}
	return NULL;
}

/**
 * @brief
 * Returns the number of frames that constitute this animation or 0 if @panimation_group=NULL.
 */
unsigned char get_nb_animations(AnimationGroup* panimation_group){
	if (panimation_group!=NULL){
		return panimation_group->nb_animations;
	}
	return 0;
}

/**
 * @brief
 * Returns the id of the active animation (between 0 and nb_animations) or 0 if @panimation_group=NULL.
 */
unsigned char get_id_active(AnimationGroup* panimation_group){
	if (panimation_group!=NULL){
		return panimation_group->id_active;
	}
	return 0;
}

/**
 * @brief
 * Changes the id of the active animation (between 0 and nb_animations).
 */
void set_id_active(AnimationGroup* panimation_group, unsigned char id_active){
	//printf("nb anims: %d\n", panimation_group->nb_animations);
	//printf("id active: %d\n", panimation_group->id_active);
	if (panimation_group!=NULL){
		if (id_active>=panimation_group->nb_animations){// Remet dans l'interval
			panimation_group->id_active=panimation_group->nb_animations-1;
		}
		if (id_active!=panimation_group->id_active){// Reset dt of the last active animation to 0
			get_active(panimation_group)->dt=0;
		}
		panimation_group->id_active=id_active;
	}
}

/**
 * @brief
 * Get the actual dt in seconds spend since the begginig of the active animation.
 * @return
 * -1 if panimation_group=NULL
 * 
 */
double get_dt_animation_group(AnimationGroup* panimation_group){
	if (panimation_group!=NULL){
		return get_dt_animation(panimation_group->panimations[panimation_group->id_active]);
	}
	return -1;
}

/**
 * @brief
 * Adds to the actual dt of the active animation.
 * @param
 * @dt in seconds
 */
void add_dt_animation_group(AnimationGroup* panimation_group, double dt){
	if (panimation_group!=NULL){
		//printf("add_dt_animation_group\n");
		add_dt_animation(panimation_group->panimations[panimation_group->id_active], dt);
	}else{
		printf("panimation_group is NULL\n");
	}
}



// Methods
/**
 * @brief
 * Switch to the next frame
 */
void next_animation_group(AnimationGroup* panimation_group){
	if (panimation_group!=NULL){
		next_animation(panimation_group->panimations[panimation_group->id_active]);
	}
}

/**
 * @brief
 * Switch to the previous frame
 */
void previous_animation_group(AnimationGroup* panimation_group){
	if (panimation_group!=NULL){
		previous_animation(panimation_group->panimations[panimation_group->id_active]);
	}
}

/**
 * @brief
 * Reset to the first frame.
 */
void first_animation_group(AnimationGroup* panimation_group){
	if (panimation_group!=NULL){
		first_animation(panimation_group->panimations[panimation_group->id_active]);
	}
}

/**
 * @brief
 * Reset to the first frame.
 */
void last_animation_group(AnimationGroup* panimation_group){
	if (panimation_group!=NULL){
		last_animation(panimation_group->panimations[panimation_group->id_active]);
	}
}

