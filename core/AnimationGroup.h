/*
 * AnimationGroup.h
 */


#ifndef ANIMATIONGROUP_H_
#define ANIMATIONGROUP_H_

#define MAX_NB_ANIMATIONS 10			// Max nb of animations for an animation group


/**
* struct AnimationGroup
* @brief
* Link to a file. Cycles through 
* the corresponding sprites in the image
*/
typedef struct{
    char* filename;								// Name of the file where to find the image.
    
    //Animation** panimations[MAX_NB_ANIMATIONS];
    Animation* panimations[MAX_NB_ANIMATIONS];
    unsigned char sz_panimations;
    
}AnimationGroup;


// Constructors/Destructors
AnimationGroup* newAnimationGroup();
//AnimationGroup* newAnimationGroup(char* filename, char data[][2]);
AnimationGroup* newAnimationGroup(char* filename, char* data[]);			//data are grouped by pair 
void freeAnimationGroup(AnimationGroup* panimation_group);

//Getters/Setters
char* getFilename(AnimationGroup* panimation_group);
void setFilename(AnimationGroup* panimation_group, char* filename);

// Methods
void next(AnimationGroup* panimation_group);
void previous(AnimationGroup* panimation_group);


#endif /*AnimationGroup*/
