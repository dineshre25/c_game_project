/*
 * AnimationGroup.h
 */


#ifndef ANIMATIONGROUP_H_
#define ANIMATIONGROUP_H_

#include <string.h>
#include <stdlib.h>
#include "stdio.h"

#include "debug.h"
#include "Game_info.h"
#include "../view/display.h"
#include "Animation.h"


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
    char filename[MAX_LEN_FILENAME];								// Name of the file where to find the image.
    Animation** panimations;
    unsigned char nb_animations;
    unsigned char id_active;            // Between 0 and nb_animations-1
    // Time
    double dt;

    sfTexture* ptexture;                // Pointer to the texture
    sfSprite* psprite;                  // Poiter to the sprite
}AnimationGroup;


// Constructors/Destructors
AnimationGroup* new_animation_group(const char* filename, const float data[][11], unsigned char nb_animations);
void free_animation_group(AnimationGroup* panimation_group);

//Getters/Setters
Animation* get_active(AnimationGroup* panimation_group);
void set_id_active(AnimationGroup* panimation_group, unsigned char id_active);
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
