/*
 * Character.h
 */



#ifndef CHARACTER_H_
#define CHARACTER_H_

#include <string.h>
#include <stdio.h>

#include "debug.h"
#include "Point.h"
#include "Hitbox.h"
#include "AnimationGroup.h"

// Macros
#define LIFE life[0]
#define MAX_LIFE life[1]
#define FALL_SPEED_DAMAGE 10


/**
* struct Character
* @brief
* Represents a character in our game
*/
typedef struct {
	CharacterType type;					// Class type of the character
    unsigned char life[2];				// In order: Actual nb of lives, Max nb of lives (typically 3)

    Point* pcoords;						// Where the character is currently at (top left corner)
    Point* pspeed;						// Vector to the speed the character currently has. Speed in game unit per second (keeps increasing while the button is pressedtill max speed is reached)
    
    float max_speed;					// Maximum speed when running (game-unit/s)
    float jump_speed;					// Vertical speed that is added when the character jumps (game-unit/s)
    float acc;							// Acceleration (game-unit/s²)
    
    Hitbox* phit_box;           		// Pointer to the hitbox

    sfTexture* ptexture;                // Pointer to the texture
    sfSprite* psprite;                  // Poiter to the sprite
    AnimationGroup* panimation_group;	// Sprite-sheet

    int pcoin;                          // Nb coin
    int flag_jmp;                       // True if can jump, false otherwise
}Character;


// Constructors/Destructors
Character* new_character_default();
Character* new_character(CharacterType type, Point coords);
void free_character(Character* pcharacter);


// Getters/setters
void set_speed(Character* pcharacter, Point speed);

// Methods
void add_dt_character(Character* pcharacter, double dt);
void load_type_character(Character* pcharacter, CharacterType type);    // TODO: Changes the whole character
void lose_life(Character* pcharacter);
void move_character(Character* pcharacter, double dt);
void left_character(Character* pcharacter, double dt);
void right_character(Character* pcharacter, double dt);
void jump_character(Character* pcharacter, double dt);

int is_dead(Character* pcharacter);

#endif /*Character.h*/
