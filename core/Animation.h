/*
 * Animation.h
 */


#ifndef ANIMATION_H_
#define ANIMATION_H_

#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <SFML/Graphics.h>
#include "time.h"

#include "debug.h"
#include "Game_info.h"



/**
* struct Animation
* @brief
* Link to a file. Cycles through the corresponding 
* sprites in the image given the passage of time
 *
 * Margins:
 * ###################
 * #     y1 |        #
 * #    ########     #
 * #--->#      #<----#
 * # x1 #      # x2  #
 * #    ########     #
 * #     y2 |        #
 * ###################
*/
typedef struct{
    //Files
    char filename[MAX_LEN_FILENAME];    // Name of the file were to find the image.
    unsigned int w, h;					// Width and height of one frame in pixels
    unsigned int start_x, start_y;		// Positon of the top left corner of the first frame
    unsigned int marginx1, marginx2, marginy1, marginy2;		// Offsets on the selected frame
    float scale;						// Scale of the images when rendered.

    //Sprites
    unsigned char nb_sprites;			// The number of different sprites contained by the AnimationGroup.
    unsigned char id;					// Id of the active sprite. Between [0, nb_sprites-1]
    
    // Time
    double dt;							// Time duration since the first frame of the animation (Maybe useless)
    double duration;					// Duration of the animation in seconds
}Animation;


// Constructors/Destructors
Animation* new_animation(const char* filename, const float data[11]);
void free_animation(Animation* panimation);
Animation* copy_animation(Animation* panimation);

//Getters/Setters
char* get_filename_animation(Animation* panimation);
void set_filename_animation(Animation* panimation, char* filename);
unsigned int get_width(Animation* panimation);
void set_width(Animation* panimation, unsigned int width);
unsigned int get_height(Animation* panimation);
void set_height(Animation* panimation, unsigned int height);
unsigned int get_start_x(Animation* panimation);
void set_start_x(Animation* panimation, unsigned int start_x);
unsigned int get_start_y(Animation* panimation);
void set_start_y(Animation* panimation, unsigned int start_y);
// TODO getters for margins
float get_scale(Animation* panimation);
void set_scale(Animation* panimation, float scale);
unsigned char get_nb_sprites(Animation* panimation);
void set_nb_sprites(Animation* panimation, unsigned char nb_sprites);
unsigned char get_id(Animation* panimation);
void set_id(Animation* panimation, unsigned char id);
double get_dt_animation(Animation* panimation);
void add_dt_animation(Animation* panimation, double dt);
double get_duration(Animation* panimation);
void set_duration(Animation* panimation, double duration);


// Methods
void next_animation(Animation* panimation);
void previous_animation(Animation* panimation);
void first_animation(Animation* panimation);
void last_animation(Animation* panimation);



#endif /* Animation.h */
