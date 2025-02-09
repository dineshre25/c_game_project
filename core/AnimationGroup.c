/*
 * AnimationGroup.c
 */

#include "AnimationGroup.h"


// Constructors/Destructors
AnimationGroup* new_animation_group(){
	AnimationGroup* panimation_group=(AnimationGroup*)malloc(sizeof(AnimationGroup));
	panimation_group->filename="";
	panimation_group->sz_panimations=0;
	return panimation_group;
}

AnimationGroup* new_animation_group(char* filename, char* data[]){			//data are grouped by pair 
	AnimationGroup* panimation_group=(AnimationGroup*)malloc(sizeof(AnimationGroup));
	panimation_group->filename=filename;
	panimation_group->sz_panimations=0;
	return panimation_group;
}

void free_animation_group(AnimationGroup* panimation_group){
	free(panimation_group);
}


//Getters/Setters
char* get_filename(AnimationGroup* panimation_group){
	return panimation_group->filename;
}

void set_filename(AnimationGroup* panimation_group, char* filename){
	panimation_group->filename=filename;
}


// Methods
/**
 * @brief
 * Switch to the next frame
 */
void next(AnimationGroup* panimation_group){
	if (panimation_group!=NULL){
		;
	}
}

/**
 * @brief
 * Switch to the previous frame
 */
void previous(AnimationGroup* panimation_group){
	if (panimation_group!=NULL){
		;
	}
}
