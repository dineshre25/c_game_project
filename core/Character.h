/*
 * Character.h
 */



#ifndef CHARACTER_H_
#define CHARACTER_H_

#include <string.h>
#include <stdio.h>


#include "Point.h"
#include "Hitbox.h"
#include "AnimationGroup.h"

// Macros
#define MIN_SPEED speed_lim[0]
#define MAX_SPEED speed_lim[1]
#define LIFE life[0]
#define MAX_LIFE life[1]

enum Character_type{PEASANT, KNIGHT, WIZARD, FIREELEMENTAL, ENT};
enum Character_specifics{						// Specifics (speed, ...) attached to a class.
	PEASANT, KNIGHT, WIZARD, FIREELEMENTAL, ENT};

/**
* struct Character
* @brief
* Represents a character in our game
*/
typedef struct {
	Character_type type;
    Point* pcoords;						// Where the character is currently at.
    Point* pspeed;						// Vector to the speed the character currently has. Speed in game unit per second (keeps increasing while the button is pressedtill max speed is reached)
    
    int speed_lim[2];					// In order min, and max speed (game-unit/s)
    int acc;
    
    unsigned char life[2];				// In order: Actual nb of lives, Max nb of lives (typically 3)

    Hitbox* phit_box;           		// Pointer to the hitbox

    AnimationGroup* panimation_group;
}Character;

// Constructors/Destructors
Character* newCharacter();
Character* newCharacter(Point coords);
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
void jump(Character* pcharacter, int direction);

int isDead(Character* pcharacter);

#endif /*Character.h*/
