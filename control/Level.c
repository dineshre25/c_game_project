/*
 * Level.c
 */



#include "Level.h"





// Methods
/**
 * @brief
 * Computes one simple step.
 */
void iterate(Level* plevel, double dt) {
    // All animtions on characters are updated
    for (int i=0 ; i<plevel->nb_characters ; i++){
        add_dt_character(plevel->pcharacters[i], dt);

        // Apply gravit acc on the character
        //if (plevel->pcharacters[i])
        translate(plevel->pcharacters[i]->pspeed, 0, G);
    }
    add_dt_map(plevel->pmap, dt);
}

/**
 * @brief
 * Run for the number of frames provided.
 * If @steps=0 infinite loop
 */
void main_loop(Level* plevel, unsigned int steps) {

    time_t t1=time(NULL);// First time point

    unsigned int i=0;
    while (i<=steps){
        time_t t2=time(NULL);// Second time point

        double dt=difftime(t2, t1);// Delta t

        if (dt>=1/plevel->fps){
            iterate(plevel, dt);//.

            printf("FPS %f\n", dt);
            t1=t2;
            if (steps!=0){//If steps is not null
                i++;
            }
        }
    }
}
