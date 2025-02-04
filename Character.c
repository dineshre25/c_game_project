

#include "Character.h"

/**
* Constructor to a new Character
* @param[in] : no arguments
* @return :
*/
Character* newCharacter() {
    Character* newChar = malloc(sizeof(Character));
    newChar->pcoords = newPoint();
    newChar->speed_max = 10;

    newChar->phit_box = newHitbox(-60, 60, 60, -60);
    newChar->panimation = newAnimation("default");
    return newChar;
}


/**
* Constructor to a new Character
* @param : Point* pcoords, float speed_max
*/
Character* newCharacter(Point* pcoords, float speed_max) {
    Character* newChar = malloc(sizeof(Character));
    newChar->pcoords = newPoint();
    newChar->speed_max = speed_max;

    newChar->phit_box = newHitbox(-60, 60, 60, -60);
    newChar->panimation = newAnimation("default");
    return newChar;
}


/**
* Constructor to a new Character
* @param : Point coords, float speed_max, Hitbox* phit_box
*/
/*Character* newCharacter(Point coords, float speed_max, Hitbox* phit_box) {
    Character* newChar = malloc(sizeof(Character));
    Character* newChar = malloc(sizeof(Hitbox));
}*/


/**
* Constructor to a new Character
* @param : no arguments
*/
Character* copyCharacter(Character* pcharacter){
    Character* newChar = malloc(sizeof(Character));
    newChar->pcoords = copyPoint(pcharacter->pcoords);
    newChar->speed_max = character->speed_max;
}


void freeCharacter(Character* pcharacter) {
    free(pcharacter->pcoords);
    free(pcharacter->phit_box);
    free(pcharacter->panimation);
    free(pcharacter);
}


/**
* @brief Renders the character to a position in the window.
* @param[in] : Point \p position to be rendered
*/
void renderCharacter(Window* pwindow, Renderer* prenderer, Point position) {
    Character* character = (Character*)pcharacter->pcoords;
}

