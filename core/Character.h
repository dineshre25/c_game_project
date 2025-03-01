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
#include "Game_info.h"

// Macros
#define MIN_SPEED speed_lim[0]
#define MAX_SPEED speed_lim[1]
#define LIFE life[0]
#define MAX_LIFE life[1]


/**
* struct Character
* @brief
* Represents a character in our game
*/
typedef struct {
	CharacterType type;
    Point* pcoords;						// Where the character is currently at.
    Point* pspeed;						// Vector to the speed the character currently has. Speed in game unit per second (keeps increasing while the button is pressedtill max speed is reached)
    
    int speed_lim[2];					// In order min, and max speed (game-unit/s)
    int acc;
    
    unsigned char life[2];				// In order: Actual nb of lives, Max nb of lives (typically 3)

    Hitbox* phit_box;           		// Pointer to the hitbox

    AnimationGroup* panimation_group;	// Sprite-sheet
}Character;

// Constructors/Destructors
Character* new_character_default();
Character* new_character(CharacterType type, Point coords);
Character* copy_character(const Character* pcharacter);
void free_character(Character* pcharacter);

// Getters/setters
unsigned int get_life(Character* pcharacter);
void set_life(Character* pcharacter, unsigned int life);
unsigned int get_max_life(Character* pcharacter);
void set_max_life(Character* pcharacter, unsigned int max_life);
unsigned int get_speed(Character* pcharacter);
void set_speed(Character* pcharacter, unsigned int speed);
unsigned int get_min_speed(Character* pcharacter);
void set_min_speed(Character* pcharacter, unsigned int min_speed);
unsigned int get_max_speed(Character* pcharacter);
void set_max_speed(Character* pcharacter, unsigned int max_speed);

// Methods
void lose_life(Character* pcharacter);
void move(Character* pcharacter, int direction, float dt);
void jump(Character* pcharacter, int direction);

int is_dead(Character* pcharacter);

#endif /*Character.h*/
