/*
 * AnimationGroup.h
 */


#ifndef ANIMATIONGROUP_H_
#define ANIMATIONGROUP_H_

#include <stdlib.h>
#include "stdio.h"

#include "Animation.h"

//#define MAX_NB_ANIMATIONS 10			// Max nb of animations for an animation group


/**
* struct AnimationGroup
* @brief
* Link to a file. Cycles through the 
* corresponding sprites in the image.
* Accept multiple animations with different
* durations.
* Animations are supposed to be stacked on 
* top of each other in the provided file.
*/
typedef struct{
    char* filename;								// Name of the file where to find the image.
    Animation** panimations;
    unsigned char nb_animations;
    unsigned char id_active;
    // Time
    double dt;
}AnimationGroup;


// Constructors/Destructors
AnimationGroup* new_animation_group(char* filename, float data[][7], unsigned char nb_animations);
//AnimationGroup* copy_animation_group(AnimationGroup* panimation_group);
void free_animation_group(AnimationGroup* panimation_group);

//Getters/Setters
char* get_filename_animation_group(AnimationGroup* panimation_group);
void set_filename_animation_group(AnimationGroup* panimation_group, char* filename);
Animation* get_active(AnimationGroup* panimation_group);
unsigned char get_nb_animations(AnimationGroup* panimation_group);
//void set_nb_animations(AnimationGroup* panimation_group);             //TODO
unsigned char get_id_active(AnimationGroup* panimation_group);
void set_id_active(AnimationGroup* panimation_group, unsigned char id_active);
double get_dt_animation_group(AnimationGroup* panimation_group);
void add_dt_animation_group(AnimationGroup* panimation_group, double dt);
//Over Animation

// Methods
void next_animation_group(AnimationGroup* panimation_group);
void previous_animation_group(AnimationGroup* panimation_group);
void first_animation_group(AnimationGroup* panimation_group);
void last_animation_group(AnimationGroup* panimation_group);

/*void set_data(AnimationGroup* panimation_group, float data[][4], unsigned char nb_animations);
void addAnimation(AnimationGroup* panimation_group, char* filename);*/


#endif /* AnimationGroup */
