/*
 * Character.h
 */



#ifndef CHARACTER_H_
#define CHARACTER_H_

#include <string>
#include "Point.h"
#include "Hitbox.h"
#include "Animation.h"

/**
* struct Character
* @brief:
* Represents a character in our game
*/
struct Character {
    std::string filename;
    Point* pcoords;
    float speed;
    static float max_speed;
    float life;
    static float max_life;

    Hitbox* phit_box;                // Pointer to the hitbox

    Animation* panimation;
    sfSprite* psprite;                // Pointer to the sprite actually being displayed.
}

Character* newCharacter();
Character* newCharacter(Point coords, float speed_max);
//Character* newCharacter(Point coords, float speed_max, Hitbox* phit_box);
Character* copyCharacter(Character* pcharacter);
void freeCharacter(Character* pcharacter);

void renderCharacter(Window* pwindow, Renderer* prenderer, Point position);

void hit(float val);


float getLife(Character* pcharacter);
void setLife(Character* pcharacter, float life);
float getMaxLife(Character* pcharacter);
void setMaxLife(Character* pcharacter, float life);
float getSpeed(Character* pcharacter);
void setSpeed(Character* pcharacter, float speed);
float getMaxSpeed(Character* pcharacter);
void setMaxSpeed(Character* pcharacter, float speed);


#endif /*Character.h*/