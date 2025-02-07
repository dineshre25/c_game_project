

#include "AnimationGroup.h"


// Constructors/Destructors
AnimationGroup* newAnimationGroup(){
	AnimationGroup* panimation_group=(AnimationGroup*)malloc(sizeof(AnimationGroup));
	panimation_group->filename="";
	panimation_group->sz_panimations=0;
	return panimation_group;
}

AnimationGroup* newAnimationGroup(char* filename, char* data[]){			//data are grouped by pair 
	AnimationGroup* panimation_group=(AnimationGroup*)malloc(sizeof(AnimationGroup));
	panimation_group->filename=filename;
	panimation_group->sz_panimations=0;
	return panimation_group;
}

void freeAnimationGroup(AnimationGroup* panimation_group){
	free(panimation_group);
}


//Getters/Setters
char* getFilename(AnimationGroup* panimation_group){
	return panimation_group->filename;
}

void setFilename(AnimationGroup* panimation_group, char* filename){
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
