/*
 * Animation.h
 */


#ifndef ANIMATION_H_
#define ANIMATION_H_

/**
* struct Animation
* @brief:
* Link to a file. Cycles through 
* the corresponding sprites in the image
*/
typedef struct{
    char * filename;				// Name of the file were to find the image.
    unsigned char active_sprite_nb;		// Between [0, nb_sprites]
    char nb_sprites;							//The number of different sprites contained by the animation.
}Animation;

void next(Animation * panimation);

#endif
