/*
 * Character.h
 */



#ifndef CHARACTER_H_
#define CHARACTER_H_

#include <string.h>
#include <iostream.h>

#include "Point.h"
#include "Hitbox.h"
#include "Animation.h"

// A few macross
#define MIN_SPEED speedx[0]
#define SPEED speedx[1]
#define MAX_SPEED speedx[2]
#define LIFE life[0]
#define MAX_LIFE life[1]


/**
* struct Character
* @brief:
* Represents a character in our game
*/
struct Character {
    Point* pcoords;						// Where the character is currently at.
    
    int speedx[3];						// In order min, actual, and max speed alongside x axis (game-unit/s)
    int accx;
    //int speedx;						// Speed in game unit per second (keeps increasing while the button is pressedtill max speed is reached)
    //static int min_speed;				// Immediate speed after clicking the button.
    //static int max_speed;				// Max speed along x axis
    
    unsigned char life[2];				// In order: Actual nb of lives, Max nb of lives (typically 3)
    //unsigned char lifes;				// Nb of lives
    //unsigned char max_life;			// Max nb of lives (typically 3)

    Hitbox* phit_box;           		// Pointer to the hitbox

    Animation* panimation;
}

// Constructors/Destructors
Character* newCharacter();
Character* newCharacter(const Point& coords);
//Character* newCharacter(Point coords, float speed_max, Hitbox* phit_box);
Character* copyCharacter(const Character* pcharacter);
void freeCharacter(Character* pcharacter);

// Getters/setters
unsigned int getLife(Character* pcharacter);
void setLife(Character* pcharacter, unsigned int life);
unsigned int getMaxLife(Character* pcharacter);
void setMaxLife(Character* pcharacter, unsigned int max_life);
unsigned int getSpeed(Character* pcharacter);
void setSpeed(Character* pcharacter, unsigned int speed);
unsigned int getMinSpeed(Character* pcharacter);
void setMinSpeed(Character* pcharacter, unsigned int min_speed);
unsigned int getMaxSpeed(Character* pcharacter);
void setMaxSpeed(Character* pcharacter, unsigned int max_speed);

// Methods
void loseLife(Character* pcharacter);
void move(Character* pcharacter, int direction, float dt);

int isDead(Character* pcharacter);

// Display (temporary)
void renderCharacter(Window* pwindow, Renderer* prenderer, Point position);

#endif /*Character.h*/
