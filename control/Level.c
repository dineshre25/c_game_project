/*
 * Level.c
 */



#include <stdio.h>
#include <stdlib.h>

#include "Level.h"





// Methods
void main_loop(Level* plevel) {
    while (true){
        unsigned int i;
        for (i=0 ; i<plevel->nb_characters ; i++){
            //Point* pp= init_point(0, G);
            translate(plevel->pcharacters[i]->pspeed, 0, G);
        }
    }

}
