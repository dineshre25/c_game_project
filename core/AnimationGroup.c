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
 * {{w, h, nb_sprites, duration, offsety}, ...}	// offsety in reference to the precedent line
 * Exemple: {16, 16, 4, 1, 0}
 */
AnimationGroup* new_animation_group(char* filename, float data[][5], unsigned char nb_animations){
	AnimationGroup* panimation_group=(AnimationGroup*)malloc(sizeof(AnimationGroup));
	panimation_group->filename=filename;
	Animation** panimations=calloc(sizeof(Animation*), nb_animations);
	for (int i(0) ; i<nb_animations ; i++){
		panimations[i]=new_animation(filename, data[i]);
	}
	panimation_group->sz_panimations=0;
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
	panimation_group->filename=filename;
}

unsigned char get_nb_animations(AnimationGroup* panimation_group){
	return panimation_group->nb_animations;
}

unsigned char get_id_active(AnimationGroup* panimation_group){
	return panimation_group->id_active;
}

void set_id_active(AnimationGroup* panimation_group, unsigned char id_active){
	if (id_active<nb_animations){
		panimation_group->id_active=id_active;
	}else{
		panimation_group->id_active=nb_animations;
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
