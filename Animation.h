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
struct Animation {
    std::string filename;				// Name of the file were to find the image.
    unsigned char active_sprite_nb;		// Between [0, nb_sprites]
    nb_sprites;							//The number of different sprites contained by the animation.
}

void next(Animation* panimation);

#endif
