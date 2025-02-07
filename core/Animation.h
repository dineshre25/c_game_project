/*
 * Animation.h
 */


#ifndef ANIMATION_H_
#define ANIMATION_H_


/**
* struct Animation
* @brief
* Link to a file. Cycles through 
* the corresponding sprites in the image
*/
typedef struct{
    char* filename;						// Name of the file were to find the image.
    
    //FILE* pfile;						// Pointer to the open file.
    unsigned char id;					// Id of the active sprite. Between [0, nb_sprites]
    unsigned char nb_sprites;			// The number of different sprites contained by the AnimationGroup.
    //std::duration dt;					// Duration
    float duration;						// Duration of the animation in seconds
}Animation;


// Constructors/Destructors
Animation* newAnimation();
Animation* newAnimation(char* filename, float data[2]={0,1});		// Creates a new Animation given the nb of sprites and duration of the animation
void freeAnimation(Animation* panimation);
Animation* copyAnimation(Animation* panimation);

//Getters/Setters
char* getFilename(Animation* panimation);
void setFilename(Animation* panimation, char* filename);
unsigned char getId(Animation* panimation);
void setId(Animation* panimation, unsigned char id);
unsigned char getNbSprites(Animation* panimation);
void setNbSprites(Animation* panimation, unsigned char nb_sprites);
float getDuration(Animation* panimation);
void setDuration(Animation* panimation, float duration);

// Methods
void next(Animation* panimation);
void previous(Animation* panimation);

#endif		/*Animation.h*/
