/*
 * Animation.h
 */


#ifndef ANIMATION_H_
#define ANIMATION_H_

#include <stdlib.h>
#include <SFML/Graphics.h>
#include <SFML/System.h>
#include "time.h"


/**
* struct Animation
* @brief
* Link to a file. Cycles through 
* the corresponding sprites in the image
*/
typedef struct{
    char* filename;						// Name of the file were to find the image.
    unsigned int w, h;					// Width and height of one frame in pixels
    unsigned int start_x, start_y;		// Positon of the top left corner of the first frame
    unsigned char nb_sprites;			// The number of different sprites contained by the AnimationGroup.
    //FILE* pfile;						// Pointer to the open file.
    unsigned char id;					// Id of the active sprite. Between [0, nb_sprites-1]
    //std::duration dt;					// Duration
    float duration;						// Duration of the animation in seconds
}Animation;


// Constructors/Destructors
/*Animation* new_animation();*/
Animation* new_animation(char* filename, float data[6]);
void free_animation(Animation* panimation);
Animation* copy_animation(Animation* panimation);

//Getters/Setters
char* get_filename(Animation* panimation);
void set_filename(Animation* panimation, char* filename);
unsigned char get_id(Animation* panimation);
void set_id(Animation* panimation, unsigned char id);
unsigned char get_nb_sprites(Animation* panimation);
void set_nb_sprites(Animation* panimation, unsigned char nb_sprites);
float get_duration(Animation* panimation);
void set_duration(Animation* panimation, float duration);
unsigned int get_width(Animation* panimation);
void set_width(Animation* panimation, unsigned int width);
unsigned int get_height(Animation* panimation);
void set_height(Animation* panimation, unsigned int height);
unsigned int get_start_x(Animation* panimation);
void set_start_x(Animation* panimation, unsigned int start_x);
unsigned int get_start_y(Animation* panimation);
void set_start_y(Animation* panimation, unsigned int start_y);

void set_t(Animation* panimation, std::difftime dt);

// Methods
void next(Animation* panimation);
void previous(Animation* panimation);
void first(Animation* panimation);



#endif /* Animation.h */
