//
// Created by parallels on 2/4/25.
//

#ifndef TIMER_H_
#define TIMER_H_

#include "debug.h"
#include "Game_info.h"


/**
 * @struct Timer
 * @brief Represents a rectangular hitbox for collision detection.
 *
 * This structure defines a timer and basic start-stop-reset methods
 * to display a time on the screen.
 */
typedef struct {
    Point * time;      //Point en haut à gauche
    float width;     //Largeur de la hitbox
    float height;      //Hauteur de la hitbox
}Timer;


// Constructors / Destructors


#endif /* TIMER_H_ */
