/*
 * AnimationGroup.c
 */

#include "AnimationGroup.h"


// Constructors/Destructors
/**
 * @brief
 * {
 * {w, h, nb_sprites, duration, offsetx, offsety},
 * ...
 * }
 * offsetx is an offset in reference to the left border of the image
 * offsety is an offset in reference to the precedent line
 * Exemple: {{16, 16, 4, 1, 0, 0}} is a single animation AnimationGroup with no offset
 */
AnimationGroup* new_animation_group(char* filename, float data[][6], unsigned char nb_animations){
	AnimationGroup* panimation_group=(AnimationGroup*)malloc(sizeof(AnimationGroup));
	
	panimation_group->filename=filename;
	Animation** panimations=calloc(sizeof(Animation*), nb_animations);// Reserves the memory space for Animation*
	unsigned int y=0;

	unsigned char i;
	for (i=0 ; i<nb_animations ; i++){
		y+=data[i][5];		// Adding the y-offset
		float data_an[6]={data[i][4], (float)y, data[i][0], data[i][1], data[i][2], data[i][3]};
		panimations[i]=new_animation(filename, data_an);
		y+=data[i][1];		// Adding the image height for the next animation
	}
    panimation_group->nb_animations=nb_animations;
    panimation_group->id_active=0;
	
	return panimation_group;
}

void free_animation_group(AnimationGroup* panimation_group){
	if (panimation_group!=NULL){
		unsigned char i;
		for (i=0 ; i<panimation_group->nb_animations ; i++){
			free(panimation_group->panimations[i]);
		}
		free(panimation_group);
	}
}



//Getters/Setters
/**
 * @brief
 * Returns the repertory where the spritesheet can be found
 */
char* get_filename_animation_group(AnimationGroup* panimation_group){
	return panimation_group->filename;
}

/**
 * @brief
 * Set the repertory to @filename (where the spritesheet can be found)
 */
void set_filename_animation_group(AnimationGroup* panimation_group, char* filename){
	if (panimation_group!=NULL){
		panimation_group->filename=filename;
	}
}

/**
 * @brief
 * Returns the number of frames that constitute this animation.
 */
unsigned char get_nb_animations(AnimationGroup* panimation_group){
	return panimation_group->nb_animations;
}

/**
 * @brief
 * Returns the id of the active animation (between 0 and nb_animations).
 */
unsigned char get_id_active(AnimationGroup* panimation_group){
	return panimation_group->id_active;
}

/**
 * @brief
 * Gets a pointer to the active animation (identified by @id_active).
 * @return
 * Returns a pointer to the active animation.
 * NULL if panimation_group was NULL.
 */
Animation* get_id_active(AnimationGroup* panimation_group){
	return panimation_group->panimations[panimation_group->id_active];
}

/**
 * @brief
 * Changes the id of the active animation (between 0 and nb_animations).
 */
void set_id_active(AnimationGroup* panimation_group, unsigned char id_active){
	if (panimation_group!=NULL){
		if (id_active<panimation_group->nb_animations){
			panimation_group->id_active=id_active;
		}else{
			panimation_group->id_active=panimation_group->nb_animations;
		}
	}
}

/**
 * @brief
 * Get the actual dt in seconds spend since the begginig of the active animation.
 * 
 */
double get_dt_animation_group(AnimationGroup* panimation_group){
	return get_dt_animation(panimation_group->panimations[panimation_group->id_active]);
}

/**
 * @brief
 * Adds to the actual dt of the active animation.
 * @dt in seconds
 */
void add_dt_animation_group(AnimationGroup* panimation_group, double dt){
	if (panimation_group!=NULL){
		set_dt_animation(panimation_group->panimations[panimation_group->id_active], dt);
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
