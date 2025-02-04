/*
 * Character.h
 */



#ifndef CHARACTER_H_
#define CHARACTER_H_

#include "Point.h"
#include "Hitbox.h"
#include "Animation.h"

struct Character {
  //std::string name;
  Point* pcoords;
  float speed_max;

  Hitbox* phit_box;            // Pointer to the hitbox

  Animation* panimation;
}

Character* newCharacter();
Character* newCharacter(Point coords, float speed_max);
//Character* newCharacter(Point coords, float speed_max, Hitbox* phit_box);
Character* copyCharacter(Character* pcharacter);
void freeCharacter(Character* pcharacter);


#endif