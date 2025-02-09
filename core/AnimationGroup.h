/*
 * AnimationGroup.h
 */


#ifndef ANIMATIONGROUP_H_
#define ANIMATIONGROUP_H_

#define MAX_NB_ANIMATIONS 10			// Max nb of animations for an animation group


/**
* struct AnimationGroup
* @brief
* Link to a file. Cycles through the 
* corresponding sprites in the image.
* Accept multiple animation with different 
* durations.
*/
typedef struct{
    char* filename;								// Name of the file where to find the image.
    //Animation** panimations[MAX_NB_ANIMATIONS];
    Animation* panimations[MAX_NB_ANIMATIONS];
    unsigned char nb_animations;
    unsigned char id_active;
}AnimationGroup;


// Constructors/Destructors
AnimationGroup* new_animation_group();
//AnimationGroup* new_animation_group(char* filename, char data[][2]);
//AnimationGroup* new_animation_group(char* filename, char* data[]);			//data are grouped by pair
AnimationGroup* new_animation_group(char* filename, float data[][4], unsigned char nb_animations);
void free_animation_group(AnimationGroup* panimation_group);

//Getters/Setters
char* get_filename(AnimationGroup* panimation_group);
void set_filename(AnimationGroup* panimation_group, char* filename);
unsigned char get_nb_animations(AnimationGroup* panimation_group);
unsigned char get_id_active(AnimationGroup* panimation_group);
void set_id_active(AnimationGroup* panimation_group, unsigned char id_active);

void set_data(AnimationGroup* panimation_group, float data[][4], unsigned char nb_animations);
void addAnimation(AnimationGroup* panimation_group, char* filename);

// Methods
void next(AnimationGroup* panimation_group);
void previous(AnimationGroup* panimation_group);


#endif /* AnimationGroup */
