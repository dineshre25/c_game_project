/*
 * AnimationGroup.c
 */

#include "AnimationGroup.h"


// Constructors/Destructors
/*AnimationGroup* new_animation_group(){
	AnimationGroup* panimation_group=(AnimationGroup*)malloc(sizeof(AnimationGroup));
	panimation_group->filename="";
	panimation_group->sz_panimations=0;
	return panimation_group;
}*/

/**
 * {{w, h, nb_sprites, duration, offsetx, offsety}, ...}
 * offsetx is an offset in reference to the left border of the image
 * offsety is an offset in reference to the precedent line
 * Exemple: {{16, 16, 4, 1, 0, 0}} is a single animation AnimationGroup with no offset
 */
AnimationGroup* new_animation_group(char* filename, float data[][6], unsigned char nb_animations){
	AnimationGroup* panimation_group=(AnimationGroup*)malloc(sizeof(AnimationGroup));
	
	panimation_group->filename=filename;
	Animation** panimations=calloc(sizeof(Animation*), nb_animations);// Reserves the memory space for Animation*
	unsigned int y=0;
	for (unsigned char i(0) ; i<nb_animations ; i++){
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
		for (int i(0) ; i<panimation_group->nb_animations ; i++){
			free(panimations[i]);
		}
		free(panimation_group);
	}
}



//Getters/Setters
char* get_filename(AnimationGroup* panimation_group){
	return panimation_group->filename;
}

void set_filename(AnimationGroup* panimation_group, char* filename){
	if (panimation_group!=NULL){
		panimation_group->filename=filename;
	}
}

unsigned char get_nb_animations(AnimationGroup* panimation_group){
	return panimation_group->nb_animations;
}

unsigned char get_id_active(AnimationGroup* panimation_group){
	return panimation_group->id_active;
}

void set_id_active(AnimationGroup* panimation_group, unsigned char id_active){
	if (panimation_group!=NULL){
		if (id_active<nb_animations){
			panimation_group->id_active=id_active;
		}else{
			panimation_group->id_active=nb_animations;
		}
	}
}


// Methods
/**
 * @brief
 * Switch to the next frame
 */
void next(AnimationGroup* panimation_group){
	if (panimation_group!=NULL){
		panimation_group->panimations[panimation_group->id_active]->next();
	}
}

/**
 * @brief
 * Switch to the previous frame
 */
void previous(AnimationGroup* panimation_group){
	if (panimation_group!=NULL){
		panimation_group->panimations[panimation_group->id_active]->previous();
	}
}
